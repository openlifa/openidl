// A side's objects, the calls it answers and the calls it makes (SPEC.md, clause 6).
module;
#include <openidl.h>
#if __has_include(<cxxabi.h>)
#include <cstdlib>
#include <cxxabi.h>
#endif

module openidl;

import std;

namespace openidl {
namespace {

// The exceptions that cross as their type (clause 6). The others cross as `Failed', with their names.
struct Standard {
    std::string_view name;
    const std::type_info* type;
    void (*raise)(const std::string& message);
};

template <class E> void raise_as(const std::string& message) { throw E(message); }

const Standard standard[] = {
    { "std::logic_error", &typeid(std::logic_error), raise_as<std::logic_error> },
    { "std::domain_error", &typeid(std::domain_error), raise_as<std::domain_error> },
    { "std::invalid_argument", &typeid(std::invalid_argument), raise_as<std::invalid_argument> },
    { "std::length_error", &typeid(std::length_error), raise_as<std::length_error> },
    { "std::out_of_range", &typeid(std::out_of_range), raise_as<std::out_of_range> },
    { "std::runtime_error", &typeid(std::runtime_error), raise_as<std::runtime_error> },
    { "std::range_error", &typeid(std::range_error), raise_as<std::range_error> },
    { "std::overflow_error", &typeid(std::overflow_error), raise_as<std::overflow_error> },
    { "std::underflow_error", &typeid(std::underflow_error), raise_as<std::underflow_error> },
    { "std::bad_alloc", &typeid(std::bad_alloc), [](const std::string&) { throw std::bad_alloc(); } },
};

std::string name_of(const std::type_info& type) {
#if __has_include(<cxxabi.h>)
    int status = 0;
    char* name = abi::__cxa_demangle(type.name(), nullptr, nullptr, &status);
    if (status != 0 || !name) return {};
    std::string result = name;
    std::free(name);
    return result;
#else
    std::string_view name = type.name();
    for (const std::string_view word : { "class ", "struct " })
        if (name.starts_with(word)) name.remove_prefix(word.size());
    return std::string(name);
#endif
}

// The two strings of a failure.
Writer failure_of(const std::exception_ptr& thrown) {
    std::string name, message;
    try {
        std::rethrow_exception(thrown);
    } catch (const Failed& error) {
        name = error.type();
        message = error.what();
    } catch (const std::exception& error) {
        const std::type_info& type = typeid(error);
        const auto known = std::ranges::find_if(standard, [&](const Standard& s) { return *s.type == type; });
        name = known != std::end(standard) ? std::string(known->name) : name_of(type);
        message = error.what();
    } catch (...) {
        message = "an exception that is not a std::exception";
    }
    Writer out;
    out.put(name);
    out.put(message);
    return out;
}

[[noreturn]] void throw_failure(const std::string& bytes) {
    // No bytes: the other side could not even state what failed.
    if (bytes.empty()) throw std::bad_alloc();
    Reader in{ bytes };
    const auto name = in.get<std::string>();
    const auto message = in.get<std::string>();
    in.finish();
    for (const auto& known : standard)
        if (known.name == name) known.raise(message);
    throw Failed(name, message);
}

}  // namespace

namespace {
std::atomic<BufferSource> g_buffer_source{ nullptr };
}

bool set_buffer_source(BufferSource source) noexcept {
    BufferSource none = nullptr;
    return g_buffer_source.compare_exchange_strong(none, source);
}

std::shared_ptr<std::byte> Buffer::allocate(std::size_t size) {
    if (const BufferSource source = g_buffer_source.load(std::memory_order_acquire)) {
        std::shared_ptr<std::byte> memory = source(size);
        if (!memory) throw std::bad_alloc();
        return memory;
    }
    // Not `std::make_shared', anywhere in this module: on MinGW with GCC 16.2 a unit that imports `std' defines its
    // function-local tag without COMDAT, and two such definitions do not link.
    return std::shared_ptr<std::byte>(new std::byte[size](), std::default_delete<std::byte[]>());
}

Side::~Side() = default;

openidl_side Side::offered() noexcept { return { this, &Side::enter }; }

// Only a forwarder: GCC for Windows cannot assemble a function of System V's convention that also handles
// exceptions (`.seh_handlerdata used outside of .seh_proc block').
int OPENIDL_CALL Side::enter(void* self, std::uint32_t object, std::uint32_t function, const void* arguments,
                             std::uint64_t size, const void** answer, std::uint64_t* answer_size) noexcept {
    return static_cast<Side*>(self)->reply(object, function, arguments, size, answer, answer_size);
}

int Side::reply(std::uint32_t object, std::uint32_t function, const void* arguments, std::uint64_t size,
                const void** answer, std::uint64_t* answer_size) noexcept {
    *answer = nullptr;
    *answer_size = 0;
    // A call that releases the side's last object must not destroy the side under it.
    const std::shared_ptr<Side> alive = weak_from_this().lock();
    Writer out{ this };
    const int kind = this->answer(object, function, arguments, size, out);
    try {
        const std::lock_guard lock(mutex_);
        std::string& kept = answers_[std::this_thread::get_id()];
        kept = out.take();
        *answer = kept.data();
        *answer_size = kept.size();
    } catch (...) {
        return openidl_failure;
    }
    return kind;
}

int Side::answer(std::uint32_t object, std::uint32_t function, const void* arguments, std::uint64_t size,
                 Writer& answer) noexcept {
    try {
        Writer out{ this };
        if (ended_) {
            out.put(std::string("the side has ended"));
            answer = std::move(out);
            return openidl_ended;
        }
        Reader in{ arguments, size, this };
        if (function == 0) {
            in.finish();
            if (object != 0) {
                revoke(object);
            } else {
                std::unordered_map<std::uint32_t, Offered> released;
                const std::lock_guard lock(mutex_);
                ended_ = true;
                released.swap(objects_);
            }
        } else if (object == 0) {
            if (function != 1 || !make_) throw Malformed("openidl: the side makes no such object");
            in.finish();
            out.put(make_());
        } else {
            Offered offered;
            {
                const std::lock_guard lock(mutex_);
                if (const auto found = objects_.find(object); found != objects_.end()) offered = found->second;
            }
            if (!offered.dispatch) throw Malformed("openidl: the side offers no object " + std::to_string(object));
            offered.dispatch(offered.object, *this, function, in, out);
        }
        answer = std::move(out);
        return openidl_result;
    } catch (...) {
        try {
            answer = failure_of(std::current_exception());
        } catch (...) {
            answer = Writer{};
        }
        return openidl_failure;
    }
}

int Side::transfer(std::uint32_t object, std::uint32_t function, const Writer& arguments, std::string& answer) {
    if (!peer_.call) throw Ended("openidl: there is no other side");
    const void* bytes = nullptr;
    std::uint64_t size = 0;
    const int kind = peer_.call(peer_.self, object, function, arguments.bytes().data(), arguments.bytes().size(), &bytes,
                                &size);
    if (size > message_limit) throw Malformed("openidl: a message holds at most 2147483647 bytes");
    if (size != 0) answer.assign(static_cast<const char*>(bytes), static_cast<std::size_t>(size));
    return kind;
}

std::string Side::ask(std::uint32_t object, std::uint32_t function, const Writer& arguments) {
    std::string answer;
    switch (transfer(object, function, arguments, answer)) {
    case openidl_result: return answer;
    case openidl_failure: throw_failure(answer);
    case openidl_ended: {
        if (answer.empty()) throw Ended("the other side is no more");
        Reader in{ answer };
        throw Ended(in.get<std::string>());
    }
    default: throw Malformed("openidl: an answer of no kind");
    }
}

void Side::release(std::uint32_t object) noexcept {
    try {
        ask(object, 0, Writer{});
    } catch (...) {
        // A side that has ended holds nothing.
    }
}

std::uint32_t Side::lend(void* object, Dispatch dispatch, std::shared_ptr<void> keep) {
    const std::lock_guard lock(mutex_);
    objects_.emplace(++last_, Offered{ object, dispatch, std::move(keep) });
    return last_;
}

void Side::revoke(std::uint32_t object) noexcept {
    std::unordered_map<std::uint32_t, Offered>::node_type released;  // destroyed after the lock is let go
    const std::lock_guard lock(mutex_);
    released = objects_.extract(object);
}

void Side::agree(std::span<const std::uint32_t> counts, std::span<const std::string_view> blocks) {
    common_.clear();
    for (std::size_t i = 0; i < counts.size() && i < blocks.size(); ++i) common_.emplace(blocks[i], counts[i]);
}

std::uint32_t Side::common(std::string_view name, std::uint32_t all) const noexcept {
    const auto found = common_.find(name);
    return found == common_.end() ? all : std::min(found->second, all);
}

// Within a process a buffer is its address. What keeps it is an object of this side's, which the other
// releases when it has let the last copy go.
void Side::put_buffer(Writer& out, const Buffer& buffer) {
    std::uint32_t keeper = 0;
    if (buffer.size() != 0) {
        using Kept = std::pair<std::shared_ptr<std::byte>, std::shared_ptr<Side>>;
        keeper = lend(nullptr, nullptr, std::shared_ptr<Kept>(new Kept(buffer.memory(), shared_from_this())));
    }
    out.number<std::uint32_t>(keeper);
    out.number<std::uint64_t>(buffer.size());
    out.number<std::uint64_t>(reinterpret_cast<std::uintptr_t>(buffer.data()));
}

Buffer Side::get_buffer(Reader& in) {
    const auto keeper = in.number<std::uint32_t>();
    const auto size = in.number<std::uint64_t>();
    const auto address = in.number<std::uint64_t>();
    if (size == 0) return {};
    if (keeper == 0 || address == 0 || size > std::numeric_limits<std::size_t>::max())
        throw Malformed("openidl: a buffer that is nowhere");
    const auto side = shared_from_this();
    std::shared_ptr<std::byte> memory(reinterpret_cast<std::byte*>(static_cast<std::uintptr_t>(address)),
                                      [side, keeper](std::byte*) { side->release(keeper); });
    return Buffer(std::move(memory), static_cast<std::size_t>(size));
}

}  // namespace openidl
