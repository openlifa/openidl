// Calls through two sides, as a plugin and its host make them: every kind of
// value, borrowed and made objects, buffers, the failures and the end.
import std;
import openidl;
import kinds;
import generated_tests;

namespace {

std::atomic<int> failures = 0;
void check(bool held, std::string_view what) {
    if (!held) {
        std::println("FAIL {}", what);
        ++failures;
    }
}

struct Refused : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Adder final : kinds::Sink {
    std::int32_t sum = 0;
    void put(std::int32_t value) override { sum += value; }
    std::int32_t total() const override { return sum; }
};

int alive = 0;

struct Impl final : kinds::Probe {
    Impl() { ++alive; }
    ~Impl() override { --alive; }
    kinds::Everything echo(const kinds::Everything& given) override { return given; }
    std::int32_t add(std::int32_t first, std::int32_t second) const override { return first + second; }
    std::string add(const std::string& first, const std::string& second) const override { return first + second; }
    void feed(kinds::Sink& sink, std::vector<std::int32_t> values) override {
        for (const auto value : values) sink.put(value);
    }
    std::int32_t read(const kinds::Sink& sink) override { return sink.total(); }
    openidl::Buffer twice(openidl::Buffer memory) override {
        for (auto& byte : memory.bytes()) byte = static_cast<std::byte>(std::to_integer<unsigned>(byte) * 2);
        return memory;
    }
    void fail(std::int32_t which) override {
        switch (which) {
        case 0: throw std::logic_error("0");
        case 1: throw std::domain_error("1");
        case 2: throw std::invalid_argument("2");
        case 3: throw std::length_error("3");
        case 4: throw std::out_of_range("4");
        case 5: throw std::runtime_error("5");
        case 6: throw std::range_error("6");
        case 7: throw std::overflow_error("7");
        case 8: throw std::underflow_error("8");
        case 9: throw std::bad_alloc();
        case 10: throw Refused("10");
        default: throw which;
        }
    }
};

template <class E> void thrown_as(kinds::Probe& probe, std::int32_t which) {
    try {
        probe.fail(which);
        check(false, std::format("failure {} is thrown", which));
    } catch (const E& error) {
        check(typeid(error) == typeid(E), std::format("failure {} keeps its type", which));
        if constexpr (!std::same_as<E, std::bad_alloc>)
            check(std::string_view(error.what()) == std::to_string(which), std::format("failure {} keeps its message", which));
    }
}

std::string bytes_of(const kinds::Everything& value) {
    openidl::Writer out;
    out.put(value);
    return out.take();
}

// A side on a link, within one program: a call goes to the other side's `answer', and a buffer's handle is beside the
// bytes, in the order of the buffers in them.
struct Linked final : openidl::Side {
    static std::shared_ptr<Linked> make_one() { return std::shared_ptr<Linked>(new Linked); }
    Linked* other = nullptr;
    static inline std::vector<std::shared_ptr<std::byte>> memory;   // a handle is its place here and one
    static inline std::deque<std::pair<std::uint64_t, std::size_t>> arrived;

    int transfer(std::uint32_t object, std::uint32_t function, const openidl::Writer& arguments, std::string& answer) override {
        arrive(arguments);
        openidl::Writer out{ other };
        const int kind = other->answer(object, function, arguments.bytes().data(), arguments.bytes().size(), out);
        arrive(out);
        answer = out.take();
        return kind;
    }
    static void arrive(const openidl::Writer& message) {
        arrived.clear();
        for (const std::uint64_t handle : message.beside()) arrived.emplace_back(handle, 0);
    }
    void put_buffer(openidl::Writer& out, const openidl::Buffer& buffer) override {
        out.number<std::uint32_t>(0);
        out.number<std::uint64_t>(buffer.size());
        out.number<std::uint64_t>(0);
        if (buffer.size() == 0) return;
        memory.push_back(buffer.memory());
        out.beside(memory.size(), buffer.memory());
    }
    openidl::Buffer get_buffer(openidl::Reader& in) override {
        in.number<std::uint32_t>();
        const auto size = in.number<std::uint64_t>();
        in.number<std::uint64_t>();
        if (size == 0) return {};
        const std::uint64_t handle = arrived.front().first;
        arrived.pop_front();
        return openidl::Buffer(memory.at(handle - 1), size);
    }
};

int sources = 0;
std::shared_ptr<std::byte> counted(std::size_t size) {
    ++sources;
    return std::shared_ptr<std::byte>(new std::byte[size](), std::default_delete<std::byte[]>());
}

}  // namespace

int main() {
    const auto plugin = openidl::Side::create();
    const auto host = openidl::Side::create();
    plugin->serve<kinds::Probe>([] { return std::make_shared<Impl>(); });
    plugin->peer(host->offered());
    host->peer(plugin->offered());

    {
        const auto probe = host->make<kinds::Probe>();
        check(alive == 1, "an object is made");
        check(made_in_another_unit(*host)->add(1, 2) == 3, "an object made in another unit");

        kinds::Everything everything;
        everything.numbers.large = std::numeric_limits<long long>::min();
        everything.numbers.count = 0xffffffffffu;
        everything.colour = kinds::Colour::green;
        everything.level = kinds::Level::low;
        everything.bits = { true, false, true };
        everything.at = kinds::Point{ 3, 4 };
        everything.three = { 1, -2, 3 };
        everything.named = { { "a", { 1, 2 } }, { "b", {} } };
        everything.tree = { "root", { { "leaf", {} } } };
        const kinds::Everything back = probe->echo(everything);
        check(bytes_of(back) == bytes_of(everything), "a value returns as it went");
        check(back.tree.branches.size() == 1 && back.numbers.large == everything.numbers.large, "its parts too");

        check(probe->add(1) == 3, "a default argument of the declaration");
        check(probe->add(std::string("a"), std::string("b")) == "ab", "a function of the same name");

        Adder adder;
        probe->feed(adder, { 1, 2, 3 });
        check(adder.sum == 6, "a borrowed object is called back");
        check(probe->read(adder) == 6, "a borrowed object of a constant reference");
        check(probe->nested().empty(), "a function with a default");

        openidl::Buffer memory(3);
        memory.data()[0] = std::byte{ 21 };
        {
            const openidl::Buffer doubled = probe->twice(memory);
            check(doubled.data() == memory.data() && doubled.size() == 3, "a buffer is the same memory");
            check(memory.data()[0] == std::byte{ 42 }, "what the other side wrote is seen");
        }
        check(memory.memory().use_count() == 1, "a buffer is let go by both sides");
        check(probe->twice(openidl::Buffer{}).size() == 0, "an empty buffer");

        thrown_as<std::logic_error>(*probe, 0);
        thrown_as<std::domain_error>(*probe, 1);
        thrown_as<std::invalid_argument>(*probe, 2);
        thrown_as<std::length_error>(*probe, 3);
        thrown_as<std::out_of_range>(*probe, 4);
        thrown_as<std::runtime_error>(*probe, 5);
        thrown_as<std::range_error>(*probe, 6);
        thrown_as<std::overflow_error>(*probe, 7);
        thrown_as<std::underflow_error>(*probe, 8);
        thrown_as<std::bad_alloc>(*probe, 9);
        try {
            probe->fail(10);
        } catch (const openidl::Failed& error) {
            check(error.type().ends_with("Refused") && std::string_view(error.what()) == "10", "another exception is Failed");
        }
        try {
            probe->fail(11);
        } catch (const openidl::Failed& error) {
            check(error.type().empty(), "what is not an exception has no type");
        }

        std::vector<std::jthread> callers;
        for (int t = 0; t < 8; ++t)
            callers.emplace_back([&, t] {
                for (int i = 0; i < 200; ++i) {
                    check(probe->add(t, i) == t + i, "a call from one of many threads");
                    Adder mine;
                    probe->feed(mine, { t, i });
                    check(mine.sum == t + i, "a borrowed object of one of many threads");
                }
            });
    }
    check(alive == 0, "a made object is released with its last pointer");

    // A number the side does not offer: the failure says so, and nothing is called.
    openidl::Writer answer;
    check(plugin->answer(999, 1, nullptr, 0, answer) == openidl_failure, "an object that is not offered");

    const auto probe = host->make<kinds::Probe>();
    host->end();
    try {
        probe->add(1, 2);
        check(false, "an ended side");
    } catch (const openidl::Ended& error) {
        check(std::string_view(error.what()) == "the side has ended", "an ended side says so");
    }
    check(alive == 0, "the end releases what was made");

    check(openidl::set_buffer_source(&counted), "a source of buffers is stated");
    check(!openidl::set_buffer_source(&counted), "and only once");
    {
        const auto near = Linked::make_one();
        const auto far = Linked::make_one();
        near->other = far.get();
        far->other = near.get();
        far->serve<kinds::Probe>([] { return std::make_shared<Impl>(); });
        const auto linked = near->make<kinds::Probe>();
        openidl::Buffer memory(3);
        check(sources == 1, "a buffer is of the source");
        memory.data()[0] = std::byte{ 21 };
        const openidl::Buffer doubled = linked->twice(memory);
        check(doubled.data() == memory.data() && memory.data()[0] == std::byte{ 42 }, "a buffer by its handle");
        check(Linked::memory.size() == 2, "one handle each way");
    }
    Linked::memory.clear();
    check(alive == 0, "a linked object is released");

    std::println("calls: {}", failures == 0 ? "ok" : "failed");
    return failures == 0 ? 0 : 1;
}
