// openidl: the two sides of an interface (SPEC.md, clauses 4 to 7).
//
// What is generated for an interface is the module of that interface with the
// specialisations declared here: `Value' and `Enumeration' for the values it
// reaches, `Functions' for the functions of each interface, and `Interface' for
// its description, its layout and both halves of a call. Everything else --- the
// bytes, the objects of a side, the failures --- is here and in side.cpp.
module;
#include <openidl.h>

export module openidl;

import std;

export using ::openidl_call;
export using ::openidl_ended;
export using ::openidl_failure;
export using ::openidl_result;
export using ::openidl_side;

export namespace openidl {

// ---------------------------------------------------------------- failures

/// An exception of the other side's of a type that is not one of the standard ones.
class Failed : public std::runtime_error {
public:
    Failed(std::string type, const std::string& message) : std::runtime_error(message), type_(std::move(type)) {}
    /// The name of the exception's type, empty where it has none that can be told.
    [[nodiscard]] const std::string& type() const noexcept { return type_; }
private:
    std::string type_;
};

/// The other side is no more.
class Ended : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// Bytes that are not a message of the interface: a length beyond them, bytes left over, an object there is not.
class Malformed : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// The most a message has, in bytes (SPEC.md, clause 5).
inline constexpr std::size_t message_limit = 0x7fffffff;

// ---------------------------------------------------------------- buffers

/// Where the memory of a new buffer comes from (SPEC.md, clause 3.3): `size' bytes, all zero, aligned at least as
/// `operator new' aligns, released when the last pointer to it goes. A source that has none throws `std::bad_alloc'.
using BufferSource = std::shared_ptr<std::byte> (*)(std::size_t size);

/// States the source of the buffers a program makes: memory of a particular kind, such as memory another program can
/// map. It is stated once, before the first buffer is made; false where one is stated already. A program that states
/// none has memory of its own.
bool set_buffer_source(BufferSource source) noexcept;

/// Memory both sides see. A copy is the same memory, which stays for as long as either side has one.
class Buffer {
public:
    Buffer() = default;
    /// New memory of `size' bytes, all zero, of the program's source.
    explicit Buffer(std::size_t size) : size_(size) {
        if (size != 0) memory_ = allocate(size);
    }
    /// Memory that already is somewhere, released as `memory' is.
    Buffer(std::shared_ptr<std::byte> memory, std::size_t size) : memory_(std::move(memory)), size_(size) {}

    [[nodiscard]] std::byte* data() const noexcept { return memory_.get(); }
    [[nodiscard]] std::size_t size() const noexcept { return size_; }
    [[nodiscard]] std::span<std::byte> bytes() const noexcept { return { memory_.get(), size_ }; }
    [[nodiscard]] const std::shared_ptr<std::byte>& memory() const noexcept { return memory_; }

private:
    static std::shared_ptr<std::byte> allocate(std::size_t size);
    std::shared_ptr<std::byte> memory_;
    std::size_t size_ = 0;
};

// ------------------------------------------- what the generator specialises

/// A structure that is a value: `name', `fields' (a tuple of member pointers) and `names' of them.
template <class T> struct Value;
/// An enumeration: `name', `values' and `names' of its enumerators.
template <class T> struct Enumeration;
/// The functions of an interface: `name' and `list' (a tuple of `Function').
template <class I> struct Functions;
/// An interface: `name', `description', `layout', `blocks', `Proxy' and `dispatch'.
template <class I> struct Interface;

/// One function of an interface: its result, and `void(parameters...)'.
template <class R, class Signature> struct Function {
    std::string_view name;
    bool constant;   // a function of a constant object
    bool defaulted;  // not pure: its body answers for a side that does not have it
};

class Side;
class Writer;
class Reader;

/// The bytes of a value of one type (SPEC.md, clause 5).
template <class T> struct Codec;

// ---------------------------------------------------------------- the bytes

class Writer {
public:
    Writer() = default;
    explicit Writer(Side* side) : side_(side) {}

    template <std::unsigned_integral U> void number(U value) {
        char bytes[sizeof(U)];
        for (std::size_t i = 0; i < sizeof(U); ++i) bytes[i] = static_cast<char>(static_cast<std::uint64_t>(value) >> (8 * i));
        raw(bytes, sizeof(U));
    }
    void length(std::size_t n) {
        if (n > message_limit) throw Malformed("openidl: a message holds at most 2147483647 bytes");
        number(static_cast<std::uint32_t>(n));
    }
    void raw(const void* data, std::size_t size) {
        if (size > message_limit - bytes_.size()) throw Malformed("openidl: a message holds at most 2147483647 bytes");
        bytes_.append(static_cast<const char*>(data), size);
    }
    template <class T> void put(const T& value) { Codec<std::remove_cvref_t<T>>::put(*this, value); }
    /// What a side on a link sends beside the bytes, in the order it is stated: the handle of each buffer (clause 6).
    /// `kept' holds what the handle is of until the message is gone.
    void beside(std::uint64_t handle, std::shared_ptr<const void> kept = {}) {
        beside_.push_back(handle);
        kept_.push_back(std::move(kept));
    }

    [[nodiscard]] std::span<const std::uint64_t> beside() const noexcept { return beside_; }
    [[nodiscard]] const std::string& bytes() const noexcept { return bytes_; }
    [[nodiscard]] std::string take() noexcept { return std::move(bytes_); }
    [[nodiscard]] Side* side() const noexcept { return side_; }

private:
    std::string bytes_;
    std::vector<std::uint64_t> beside_;
    std::vector<std::shared_ptr<const void>> kept_;
    Side* side_ = nullptr;
};

class Reader {
public:
    explicit Reader(std::string_view bytes, Side* side = nullptr) : left_(bytes), side_(side) {}
    Reader(const void* bytes, std::uint64_t size, Side* side = nullptr) : side_(side) {
        if (size > message_limit) throw Malformed("openidl: a message holds at most 2147483647 bytes");
        if (size != 0) left_ = { static_cast<const char*>(bytes), static_cast<std::size_t>(size) };
    }

    template <std::unsigned_integral U> U number() {
        const std::string_view bytes = raw(sizeof(U));
        std::uint64_t value = 0;
        for (std::size_t i = 0; i < sizeof(U); ++i) value |= std::uint64_t(static_cast<unsigned char>(bytes[i])) << (8 * i);
        return static_cast<U>(value);
    }
    /// A number of elements of at least `least' bytes each. It is refused before memory is taken for it.
    std::size_t length(std::size_t least) {
        const std::size_t n = number<std::uint32_t>();
        if (n > left_.size() / least) throw Malformed("openidl: a length the message cannot hold");
        return n;
    }
    std::string_view raw(std::size_t size) {
        if (size > left_.size()) throw Malformed("openidl: the message ends early");
        const std::string_view head = left_.substr(0, size);
        left_.remove_prefix(size);
        return head;
    }
    template <class T> T get() {
        T value{};
        Codec<T>::get(*this, value);
        return value;
    }
    /// Every byte of a message is read.
    void finish() const {
        if (!left_.empty()) throw Malformed("openidl: the message has bytes that belong to nothing");
    }
    [[nodiscard]] Side* side() const noexcept { return side_; }

private:
    std::string_view left_;
    Side* side_ = nullptr;
};

// ---------------------------------------------------------------- a side

/// What serves a call of one object: `function' of `object', whose arguments are read and whose result is written.
using Dispatch = void (*)(void* object, Side& side, std::uint32_t function, Reader& in, Writer& out);

/// One side of a boundary: the objects it offers the other, and the calls it makes of it (SPEC.md, clause 6).
///
/// A side within a process is reached through `offered()' and calls what was given to `peer()'. A side on a
/// link derives from it and states `transfer' and how a buffer is carried; the rest is the same. A side is
/// held by `std::shared_ptr': what it made and what it lent keeps it.
class Side : public std::enable_shared_from_this<Side> {
public:
    static std::shared_ptr<Side> create() { return std::shared_ptr<Side>(new Side); }
    virtual ~Side();
    Side(const Side&) = delete;
    Side& operator=(const Side&) = delete;

    // ---- within a process
    /// What the other side calls this one through; it holds while this side does.
    [[nodiscard]] openidl_side offered() noexcept;
    /// The other side.
    void peer(openidl_side other) noexcept { peer_ = other; }

    // ---- serving
    /// Object 0's function 1 makes an object of `I' with `make'.
    template <class I> void serve(std::function<std::shared_ptr<I>()> make) {
        make_ = [this, make = std::move(make)] {
            std::shared_ptr<I> object = make();
            I* address = object.get();
            return lend(address, &Interface<I>::dispatch, std::move(object));
        };
    }
    /// One call of the other side's: 0 and the result, 1 and the failure, or 2 and a sentence, in `answer'.
    int answer(std::uint32_t object, std::uint32_t function, const void* arguments, std::uint64_t size,
               Writer& answer) noexcept;

    // ---- calling
    /// A new object of the other side's, released when the last pointer to it goes.
    template <class I> std::shared_ptr<I> make() {
        const std::string bytes = ask(0, 1, Writer{});
        Reader in{ bytes, this };
        const auto object = in.get<std::uint32_t>();
        in.finish();
        // Not `std::make_shared' (see `Buffer'): this is instantiated in every unit that calls it.
        using Proxy = typename Interface<I>::Proxy;
        return std::shared_ptr<Proxy>(new Proxy(shared_from_this(), object));
    }
    /// Tells the other side that this one will not use it again.
    void end() noexcept { release(0); }
    /// A call of `function' of the other side's `object'; the bytes of the result. A failure is thrown.
    std::string ask(std::uint32_t object, std::uint32_t function, const Writer& arguments);
    /// Function 0 of an object of the other side's. Nothing is thrown.
    void release(std::uint32_t object) noexcept;

    // ---- what the other side is told of this one's objects
    /// A number for `object', which `keep' keeps alive until it is released or revoked.
    std::uint32_t lend(void* object, Dispatch dispatch, std::shared_ptr<void> keep = {});
    void revoke(std::uint32_t object) noexcept;

    // ---- two versions (clause 7)
    /// The lines in common with the other side, for each of the blocks of this side's description in order;
    /// empty where everything is.
    void agree(std::span<const std::uint32_t> counts, std::span<const std::string_view> blocks);
    /// How many of the `all' lines of the block `name' the other side has.
    [[nodiscard]] std::uint32_t common(std::string_view name, std::uint32_t all) const noexcept;

    // ---- buffers
    virtual void put_buffer(Writer& out, const Buffer& buffer);
    virtual Buffer get_buffer(Reader& in);

protected:
    Side() = default;
    /// The call as it goes to the other side: its answer's kind, and its bytes in `answer'.
    virtual int transfer(std::uint32_t object, std::uint32_t function, const Writer& arguments, std::string& answer);

private:
    struct Offered {
        void* object = nullptr;
        Dispatch dispatch = nullptr;
        std::shared_ptr<void> keep;
    };
    std::mutex mutex_;
    std::unordered_map<std::uint32_t, Offered> objects_;
    std::uint32_t last_ = 0;
    std::function<std::uint32_t()> make_;
    std::map<std::string, std::uint32_t, std::less<>> common_;
    // What a call of this side's answered, for each thread that calls it (clause 6).
    std::map<std::thread::id, std::string> answers_;
    std::atomic<bool> ended_ = false;
    openidl_side peer_{ nullptr, nullptr };
    static int OPENIDL_CALL enter(void* self, std::uint32_t object, std::uint32_t function, const void* arguments,
                                  std::uint64_t size, const void** answer, std::uint64_t* answer_size) noexcept;
    // `answer', with its bytes kept for the thread that calls. Never part of `enter'.
    [[gnu::noinline]] int reply(std::uint32_t object, std::uint32_t function, const void* arguments, std::uint64_t size,
                                const void** answer, std::uint64_t* answer_size) noexcept;
};

/// The object of the other side's that a proxy stands for. A made one is released with it; a borrowed one is not.
class Reference {
public:
    Reference(Side& side, std::uint32_t object) noexcept : side_(&side), object_(object) {}
    Reference(std::shared_ptr<Side> side, std::uint32_t object) noexcept
        : owner_(std::move(side)), side_(owner_.get()), object_(object) {}
    Reference(const Reference&) = delete;
    Reference& operator=(const Reference&) = delete;
    ~Reference() {
        if (owner_) owner_->release(object_);
    }
    [[nodiscard]] Side& side() const noexcept { return *side_; }
    [[nodiscard]] std::uint32_t object() const noexcept { return object_; }

private:
    std::shared_ptr<Side> owner_;
    Side* side_;
    std::uint32_t object_;
};

// ---------------------------------------------------------------- the codecs

template <> struct Codec<bool> {
    static constexpr std::size_t least = 1;
    static void put(Writer& out, bool value) { out.number<std::uint8_t>(value ? 1 : 0); }
    static void get(Reader& in, bool& value) {
        const auto byte = in.number<std::uint8_t>();
        if (byte > 1) throw Malformed("openidl: a bool is 0 or 1");
        value = byte != 0;
    }
};

template <class T> requires std::integral<T> struct Codec<T> {
    static constexpr std::size_t least = sizeof(T);
    static void put(Writer& out, T value) { out.number(static_cast<std::make_unsigned_t<T>>(value)); }
    static void get(Reader& in, T& value) { value = static_cast<T>(in.number<std::make_unsigned_t<T>>()); }
};

template <class T> requires std::same_as<T, float> || std::same_as<T, double> struct Codec<T> {
    using Bits = std::conditional_t<sizeof(T) == 4, std::uint32_t, std::uint64_t>;
    static constexpr std::size_t least = sizeof(T);
    static void put(Writer& out, T value) { out.number(std::bit_cast<Bits>(value)); }
    static void get(Reader& in, T& value) { value = std::bit_cast<T>(in.number<Bits>()); }
};

template <class T> requires std::is_enum_v<T> struct Codec<T> {
    using Under = std::underlying_type_t<T>;
    static constexpr std::size_t least = sizeof(Under);
    static void put(Writer& out, T value) { out.put(static_cast<Under>(value)); }
    static void get(Reader& in, T& value) { value = static_cast<T>(in.get<Under>()); }
};

template <> struct Codec<std::string> {
    static constexpr std::size_t least = 4;
    static void put(Writer& out, const std::string& value) {
        out.length(value.size());
        out.raw(value.data(), value.size());
    }
    static void get(Reader& in, std::string& value) { value = in.raw(in.length(1)); }
};

template <class T> struct Codec<std::vector<T>> {
    static constexpr std::size_t least = 4;
    static void put(Writer& out, const std::vector<T>& value) {
        out.length(value.size());
        for (const auto& element : value) out.put<T>(element);
    }
    static void get(Reader& in, std::vector<T>& value) {
        const std::size_t n = in.length(Codec<T>::least);
        value.clear();
        value.reserve(n);
        for (std::size_t i = 0; i < n; ++i) value.push_back(in.get<T>());
    }
};

template <class T> struct Codec<std::optional<T>> {
    static constexpr std::size_t least = 1;
    static void put(Writer& out, const std::optional<T>& value) {
        out.put(value.has_value());
        if (value) out.put(*value);
    }
    static void get(Reader& in, std::optional<T>& value) {
        if (in.get<bool>()) value = in.get<T>();
        else value.reset();
    }
};

template <class T, std::size_t N> struct Codec<std::array<T, N>> {
    static constexpr std::size_t least = N * Codec<T>::least;
    static void put(Writer& out, const std::array<T, N>& value) {
        for (const auto& element : value) out.put(element);
    }
    static void get(Reader& in, std::array<T, N>& value) {
        for (auto& element : value) Codec<T>::get(in, element);
    }
};

template <class K, class T> struct Codec<std::map<K, T>> {
    static constexpr std::size_t least = 4;
    static void put(Writer& out, const std::map<K, T>& value) {
        out.length(value.size());
        for (const auto& [key, element] : value) {
            out.put(key);
            out.put(element);
        }
    }
    static void get(Reader& in, std::map<K, T>& value) {
        const std::size_t n = in.length(Codec<K>::least + Codec<T>::least);
        value.clear();
        for (std::size_t i = 0; i < n; ++i) {
            K key = in.get<K>();
            if (!value.emplace(std::move(key), in.get<T>()).second) throw Malformed("openidl: a key stated twice");
        }
    }
};

template <> struct Codec<Buffer> {
    static constexpr std::size_t least = 20;
    static void put(Writer& out, const Buffer& value) {
        if (!out.side()) throw Malformed("openidl: a buffer crosses a side");
        out.side()->put_buffer(out, value);
    }
    static void get(Reader& in, Buffer& value) {
        if (!in.side()) throw Malformed("openidl: a buffer crosses a side");
        value = in.side()->get_buffer(in);
    }
};

/// A structure: its fields in order, of those both sides have. The others keep their defaults.
template <class T> requires requires { Value<T>::fields; } struct Codec<T> {
    // A later version may have fewer of the fields in common, and never none.
    static constexpr std::size_t least = 1;
    static constexpr std::uint32_t all = std::tuple_size_v<std::remove_cvref_t<decltype(Value<T>::fields)>>;
    static std::uint32_t both(const Side* side) { return side ? side->common(Value<T>::name, all) : all; }
    static void put(Writer& out, const T& value) {
        const std::uint32_t n = both(out.side());
        [&]<std::size_t... At>(std::index_sequence<At...>) {
            ((At < n ? out.put(value.*std::get<At>(Value<T>::fields)) : void()), ...);
        }(std::make_index_sequence<all>{});
    }
    static void get(Reader& in, T& value) {
        const std::uint32_t n = both(in.side());
        [&]<std::size_t... At>(std::index_sequence<At...>) {
            ((At < n ? read(in, value.*std::get<At>(Value<T>::fields)) : void()), ...);
        }(std::make_index_sequence<all>{});
    }

private:
    template <class F> static void read(Reader& in, F& field) { Codec<F>::get(in, field); }
};

// ---------------------------------------------------------------- the calls

/// A parameter of `Signature', for the generated declarations that name it.
template <class Signature> struct Parameters;
template <class... P> struct Parameters<void(P...)> {
    static constexpr std::size_t count = sizeof...(P);
    template <std::size_t N> using at = std::tuple_element_t<N, std::tuple<std::type_identity<P>...>>::type;
};
template <class Signature, std::size_t N> typename Parameters<Signature>::template at<N> argument();

/// A parameter that is a reference to an interface: the object is on the caller's side (clause 3.2, rule 4).
template <class P> concept lent = std::is_reference_v<P> && std::is_polymorphic_v<std::remove_cvref_t<P>>;

}  // namespace openidl

namespace openidl {

// The numbers lent for one call, revoked when it has returned.
class Loans {
public:
    explicit Loans(Side& side) : side_(side) {}
    Loans(const Loans&) = delete;
    Loans& operator=(const Loans&) = delete;
    ~Loans() {
        for (const auto object : objects_) side_.revoke(object);
    }
    template <class P, class A> void write(Writer& out, A& argument) {
        if constexpr (lent<P>) {
            using I = std::remove_cvref_t<P>;
            I* object = const_cast<I*>(std::addressof(static_cast<const I&>(argument)));
            objects_.push_back(side_.lend(object, &Interface<I>::dispatch));
            out.put(objects_.back());
        } else {
            out.put<std::remove_cvref_t<P>>(argument);
        }
    }

private:
    Side& side_;
    std::vector<std::uint32_t> objects_;
};

// What one parameter of a call is read into: the value, or the proxy of a borrowed object.
template <class P> struct Slot {
    std::remove_cvref_t<P> value;
    Slot(Reader& in, Side&) : value(in.get<std::remove_cvref_t<P>>()) {}
    P&& pass() { return static_cast<P&&>(value); }
};
template <class P> requires lent<P> struct Slot<P> {
    typename Interface<std::remove_cvref_t<P>>::Proxy proxy;
    Slot(Reader& in, Side& side) : proxy(side, in.get<std::uint32_t>()) {}
    P&& pass() { return static_cast<P&&>(proxy); }
};

template <class Signature> struct Call;
template <class... P> struct Call<void(P...)> {
    template <class R, class... A>
    static R invoke(Side& side, std::uint32_t object, std::uint32_t function, A&&... arguments) {
        Writer out{ &side };
        Loans loans{ side };
        (loans.write<P>(out, arguments), ...);
        const std::string bytes = side.ask(object, function, out);
        Reader in{ bytes, &side };
        if constexpr (std::is_void_v<R>) {
            in.finish();
        } else {
            R result = in.get<R>();
            in.finish();
            return result;
        }
    }

    template <class R, class F> static void serve(Side& side, Reader& in, Writer& out, F&& function) {
        [&]<std::size_t... At>(std::index_sequence<At...>) {
            // Braces: the parameters are read in their order.
            std::tuple<std::optional<Slot<P>>...> slots;
            (std::get<At>(slots).emplace(in, side), ...);
            in.finish();
            if constexpr (std::is_void_v<R>) function(std::get<At>(slots)->pass()...);
            else out.put<std::remove_cvref_t<R>>(function(std::get<At>(slots)->pass()...));
        }(std::index_sequence_for<P...>{});
    }
};

}  // namespace openidl

export namespace openidl {

/// One call a proxy makes: `function' of the object, with `arguments' taken as `Signature' states them.
template <class R, class Signature, class... A>
R invoke(const Reference& to, std::uint32_t function, A&&... arguments) {
    return Call<Signature>::template invoke<R>(to.side(), to.object(), function, std::forward<A>(arguments)...);
}

/// One call a side answers: the arguments are read, `function' is called with them, and its result written.
template <class R, class Signature, class F> void serve(Side& side, Reader& in, Writer& out, F&& function) {
    Call<Signature>::template serve<R>(side, in, out, std::forward<F>(function));
}

/// A function number the interface does not have.
[[noreturn]] inline void no_function(std::string_view name, std::uint32_t function) {
    throw Malformed("openidl: " + std::string(name) + " has no function " + std::to_string(function));
}

// ---------------------------------------------------------------- the description (clause 4)

}  // namespace openidl

namespace openidl {

constexpr void decimal(std::string& out, std::uint64_t value) {
    char digits[20];
    std::size_t n = 0;
    do {
        digits[n++] = static_cast<char>('0' + value % 10);
        value /= 10;
    } while (value != 0);
    while (n != 0) out += digits[--n];
}

template <class T> struct Arguments;
template <class T> struct Arguments<std::vector<T>> { using element = T; };
template <class T> struct Arguments<std::optional<T>> { using element = T; };
template <class T> struct ArrayOf : std::false_type {};
template <class T, std::size_t N> struct ArrayOf<std::array<T, N>> : std::true_type {
    using element = T;
    static constexpr std::size_t size = N;
};
template <class T> struct MapOf : std::false_type {};
template <class K, class T> struct MapOf<std::map<K, T>> : std::true_type {
    using key = K;
    using element = T;
};
template <class T> inline constexpr bool is_vector = false;
template <class T> inline constexpr bool is_vector<std::vector<T>> = true;
template <class T> inline constexpr bool is_optional = false;
template <class T> inline constexpr bool is_optional<std::optional<T>> = true;
template <class> inline constexpr bool no_value = false;

// A type as a description writes it (clause 3.3): an integer by its width.
template <class T> constexpr void spell(std::string& out) {
    if constexpr (std::is_void_v<T>) out += "void";
    else if constexpr (std::same_as<T, bool>) out += "bool";
    else if constexpr (std::same_as<T, char>) out += "char";
    else if constexpr (std::same_as<T, float>) out += "float";
    else if constexpr (std::same_as<T, double>) out += "double";
    else if constexpr (std::integral<T>) {
        out += std::is_signed_v<T> ? "std::int" : "std::uint";
        decimal(out, sizeof(T) * 8);
        out += "_t";
    } else if constexpr (std::same_as<T, std::string>) out += "std::string";
    else if constexpr (is_vector<T> || is_optional<T>) {
        out += is_vector<T> ? "std::vector<" : "std::optional<";
        spell<typename Arguments<T>::element>(out);
        out += ">";
    } else if constexpr (ArrayOf<T>::value) {
        out += "std::array<";
        spell<typename ArrayOf<T>::element>(out);
        out += ", ";
        decimal(out, ArrayOf<T>::size);
        out += ">";
    } else if constexpr (MapOf<T>::value) {
        out += "std::map<";
        spell<typename MapOf<T>::key>(out);
        out += ", ";
        spell<typename MapOf<T>::element>(out);
        out += ">";
    } else if constexpr (std::same_as<T, Buffer>) out += "openidl::Buffer";
    else if constexpr (std::is_enum_v<T>) out += Enumeration<T>::name;
    else if constexpr (requires { Value<T>::name; }) out += Value<T>::name;
    else if constexpr (requires { Functions<T>::name; }) out += Functions<T>::name;
    else static_assert(no_value<T>, "openidl: not a type of a description");
}

// A parameter: a value is written without a `const' of its own.
template <class P> constexpr void spell_parameter(std::string& out) {
    if constexpr (std::is_reference_v<P>) {
        if constexpr (std::is_const_v<std::remove_reference_t<P>>) out += "const ";
        spell<std::remove_cvref_t<P>>(out);
        out += "&";
    } else {
        spell<std::remove_cv_t<P>>(out);
    }
}

template <class R, class... P>
constexpr void line(std::string& out, std::size_t number, const Function<R, void(P...)>& function) {
    out += "  ";
    decimal(out, number);
    out += " ";
    spell<std::remove_cvref_t<R>>(out);
    out += " ";
    out += function.name;
    out += "(";
    std::size_t at = 0;
    ((out += at++ ? ", " : "", spell_parameter<P>(out)), ...);
    out += ")";
    if (function.constant) out += " const";
    if (function.defaulted) out += " {}";
    out += "\n";
}

// The block of one type: an interface, an enumeration or a structure.
template <class T> constexpr void block(std::string& out) {
    if constexpr (std::is_enum_v<T>) {
        using Under = std::underlying_type_t<T>;
        out += "enum ";
        out += Enumeration<T>::name;
        out += " ";
        spell<Under>(out);
        out += "\n";
        for (std::size_t i = 0; i < Enumeration<T>::values.size(); ++i) {
            const auto value = static_cast<Under>(Enumeration<T>::values[i]);
            out += "  ";
            out += Enumeration<T>::names[i];
            out += " = ";
            if constexpr (std::is_signed_v<Under>) {
                if (value < 0) out += "-";
                decimal(out, value < 0 ? 0 - static_cast<std::uint64_t>(value) : static_cast<std::uint64_t>(value));
            } else {
                decimal(out, static_cast<std::uint64_t>(value));
            }
            out += "\n";
        }
    } else if constexpr (requires { Value<T>::fields; }) {
        out += "value ";
        out += Value<T>::name;
        out += "\n";
        [&]<std::size_t... At>(std::index_sequence<At...>) {
            ((out += "  ",
              spell<std::remove_cvref_t<decltype(std::declval<T&>().*std::get<At>(Value<T>::fields))>>(out),
              out += " ", out += Value<T>::names[At], out += "\n"),
             ...);
        }(std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<decltype(Value<T>::fields)>>>{});
    } else {
        out += "interface ";
        out += Functions<T>::name;
        out += "\n";
        std::apply([&](const auto&... function) {
            std::size_t number = 0;
            (line(out, ++number, function), ...);
        }, Functions<T>::list);
    }
}

template <class... T> constexpr std::string blocks() {
    std::string out;
    (block<T>(out), ...);
    return out;
}

}  // namespace openidl

export namespace openidl {

/// The description of the interface the first type is, with the blocks of what it reaches, in their order.
/// It is in the image as data: it is read before any of the image has run.
template <class... T> inline constexpr auto description = [] {
    std::array<char, blocks<T...>().size() + 1> text{};
    const std::string built = blocks<T...>();
    std::ranges::copy(built, text.begin());
    return text;
}();

// ---------------------------------------------------------------- two versions (clause 7)

/// The first pair of lines that differ, and the name of the block they are of; one of the lines is empty where a side
/// alone has the other. `block' is empty where the two descriptions are not of one interface.
struct Difference {
    std::string mine;
    std::string theirs;
    std::string block = {};
};

/// The lines in common, for each block of each description in its order; empty where they are equal.
struct Agreement {
    std::vector<std::uint32_t> mine;
    std::vector<std::uint32_t> theirs;
};

[[nodiscard]] std::expected<Agreement, Difference> compare(std::string_view mine, std::string_view theirs);

}  // namespace openidl

// ---------------------------------------------------------------- earlier forms (clause 7)

export namespace openidl {

/// The earlier forms of `I' that a side of it also answers for, stated by the package of a new major version of the
/// interface: a `std::tuple' of classes, each derived from `I', naming the earlier interface `earlier' and made from a
/// `std::shared_ptr<earlier>'.
template <class I> struct Earlier { using forms = std::tuple<>; };

}  // namespace openidl

namespace openidl {

// Whether a value of `From' is one of `To': the two are one thing in two versions of an interface, field by field and
// enumerator by enumerator. `Seen' are the pairs being asked of already, for a value that holds its own kind.
template <class To, class From, class... Seen> consteval bool same_value() {
    if constexpr (std::same_as<To, From> || (std::same_as<std::pair<To, From>, Seen> || ...)) {
        return true;
    } else if constexpr (std::integral<To> && std::integral<From>) {
        return !std::same_as<To, bool> && !std::same_as<From, bool> && !std::same_as<To, char> && !std::same_as<From, char>
            && sizeof(To) == sizeof(From) && std::is_signed_v<To> == std::is_signed_v<From>;
    } else if constexpr ((is_vector<To> && is_vector<From>) || (is_optional<To> && is_optional<From>)) {
        return same_value<typename Arguments<To>::element, typename Arguments<From>::element, Seen..., std::pair<To, From>>();
    } else if constexpr (ArrayOf<To>::value && ArrayOf<From>::value) {
        if constexpr (ArrayOf<To>::size == ArrayOf<From>::size)
            return same_value<typename ArrayOf<To>::element, typename ArrayOf<From>::element, Seen..., std::pair<To, From>>();
        else return false;
    } else if constexpr (MapOf<To>::value && MapOf<From>::value) {
        return same_value<typename MapOf<To>::key, typename MapOf<From>::key, Seen..., std::pair<To, From>>()
            && same_value<typename MapOf<To>::element, typename MapOf<From>::element, Seen..., std::pair<To, From>>();
    } else if constexpr (std::is_enum_v<To> && std::is_enum_v<From>) {
        if constexpr (Enumeration<To>::values.size() == Enumeration<From>::values.size()) {
            for (std::size_t i = 0; i < Enumeration<To>::values.size(); ++i)
                if (Enumeration<To>::names[i] != Enumeration<From>::names[i]
                    || static_cast<std::underlying_type_t<To>>(Enumeration<To>::values[i])
                        != static_cast<std::underlying_type_t<To>>(Enumeration<From>::values[i]))
                    return false;
            return same_value<std::underlying_type_t<To>, std::underlying_type_t<From>>();
        } else {
            return false;
        }
    } else if constexpr (requires { Value<To>::fields; Value<From>::fields; }) {
        if constexpr (Value<To>::names.size() == Value<From>::names.size()) {
            return []<std::size_t... At>(std::index_sequence<At...>) {
                return ((Value<To>::names[At] == Value<From>::names[At]
                         && same_value<std::remove_cvref_t<decltype(std::declval<To&>().*std::get<At>(Value<To>::fields))>,
                                       std::remove_cvref_t<decltype(std::declval<From&>().*std::get<At>(Value<From>::fields))>,
                                       Seen..., std::pair<To, From>>()) && ...);
            }(std::make_index_sequence<Value<To>::names.size()>{});
        } else {
            return false;
        }
    } else {
        return false;
    }
}

// A value of one form as the same value of the other (`same_value').
template <class To, class From> To converted(const From& from) {
    if constexpr (std::same_as<To, From>) {
        return from;
    } else if constexpr (std::integral<To> || std::is_enum_v<To>) {
        return static_cast<To>(from);
    } else if constexpr (is_vector<To>) {
        To to;
        to.reserve(from.size());
        for (const auto& element : from) to.push_back(converted<typename Arguments<To>::element>(element));
        return to;
    } else if constexpr (is_optional<To>) {
        return from ? To{ converted<typename Arguments<To>::element>(*from) } : To{};
    } else if constexpr (ArrayOf<To>::value) {
        return [&]<std::size_t... At>(std::index_sequence<At...>) {
            return To{ converted<typename ArrayOf<To>::element>(from[At])... };
        }(std::make_index_sequence<ArrayOf<To>::size>{});
    } else if constexpr (MapOf<To>::value) {
        To to;
        for (const auto& [key, element] : from)
            to.emplace(converted<typename MapOf<To>::key>(key), converted<typename MapOf<To>::element>(element));
        return to;
    } else {
        To to{};
        [&]<std::size_t... At>(std::index_sequence<At...>) {
            ((to.*std::get<At>(Value<To>::fields) =
                  converted<std::remove_cvref_t<decltype(to.*std::get<At>(Value<To>::fields))>>(from.*std::get<At>(Value<From>::fields))),
             ...);
        }(std::make_index_sequence<Value<To>::names.size()>{});
        return to;
    }
}

// Whether an argument of type `A' can be passed where the other form takes `P'. A borrowed object passes where its
// interface has one description in both, through the adapter of the other form (`Interface::From').
template <class P, class A> consteval bool passes() {
    using To = std::remove_cvref_t<P>;
    using From = std::remove_cvref_t<A>;
    if constexpr (lent<P>) {
        if constexpr (std::same_as<To, From>) return true;
        else if constexpr (requires { Interface<To>::forwards; Interface<From>::description; })
            return Interface<To>::forwards
                && std::string_view(Interface<To>::description) == std::string_view(Interface<From>::description);
        else return false;
    } else {
        return same_value<To, From>();
    }
}

// What is passed for one argument: the argument itself where the two types are one, else the same value in the other
// form, or the borrowed object behind an adapter.
template <class P, class A> struct Passed {
    std::remove_cvref_t<P> value;
    explicit Passed(A& from) : value(converted<std::remove_cvref_t<P>>(from)) {}
    P&& pass() { return static_cast<P&&>(value); }
};
template <class P, class A> requires std::same_as<std::remove_cvref_t<P>, std::remove_const_t<A>> struct Passed<P, A> {
    A& value;
    explicit Passed(A& from) : value(from) {}
    A& pass() { return value; }
};
template <class P, class A> requires (lent<P> && !std::same_as<std::remove_cvref_t<P>, std::remove_const_t<A>>)
struct Passed<P, A> {
    using From = std::remove_const_t<A>;
    typename Interface<std::remove_cvref_t<P>>::template From<From> value;
    explicit Passed(A& from)
        : value(std::shared_ptr<From>(std::shared_ptr<void>(), const_cast<From*>(std::addressof(from)))) {}
    P&& pass() { return static_cast<P&&>(value); }
};

template <class R, class S> consteval bool returns() {
    if constexpr (std::is_void_v<R> || std::is_void_v<S>) return std::is_void_v<R> && std::is_void_v<S>;
    else return same_value<std::remove_cvref_t<R>, std::remove_cvref_t<S>>();
}

template <class R, class S, class... P, class Call, class... A> R relayed(Call&& call, A&&... arguments) {
    std::tuple<Passed<P, std::remove_reference_t<A>>...> passed{ arguments... };
    return std::apply([&](auto&... each) -> R {
        if constexpr (std::same_as<R, std::remove_cv_t<S>>) return call(each.pass()...);
        else return converted<std::remove_cvref_t<R>>(call(each.pass()...));
    }, passed);
}

// A member function's type without its class: its result and what it takes.
template <class S, class C, class... P> std::type_identity<S(P...)> declared(S (C::*)(P...));
template <class S, class C, class... P> std::type_identity<S(P...)> declared(S (C::*)(P...) const);

template <class R, class F> struct Relay;
template <class R, class S, class... P> struct Relay<R, S(P...)> {
    template <class Call, class... A>
        requires (sizeof...(P) == sizeof...(A)) && (passes<P, A>() && ...) && (returns<R, S>())
    static R by(Call&& call, A&&... arguments) {
        return relayed<R, S, P...>(std::forward<Call>(call), std::forward<A>(arguments)...);
    }
};

}  // namespace openidl

export namespace openidl {

/// Calls `function' of `to', an object of another form of an interface, with `arguments' as that form takes them, and
/// answers its result in this form. Where an argument or the result is not one thing in both forms, there is no such
/// call: an adapter's author writes the function (SPEC.md, clause 7).
template <class R, class S, class C, class... P, class To, class... A>
    requires (sizeof...(P) == sizeof...(A)) && (passes<P, A>() && ...) && (returns<R, S>())
R relay(S (C::*function)(P...), To& to, A&&... arguments) {
    return relayed<R, S, P...>([&](auto&&... a) -> S { return (to.*function)(std::forward<decltype(a)>(a)...); },
                               std::forward<A>(arguments)...);
}
template <class R, class S, class C, class... P, class To, class... A>
    requires (sizeof...(P) == sizeof...(A)) && (passes<P, A>() && ...) && (returns<R, S>())
R relay(S (C::*function)(P...) const, To& to, A&&... arguments) {
    return relayed<R, S, P...>([&](auto&&... a) -> S { return (to.*function)(std::forward<decltype(a)>(a)...); },
                               std::forward<A>(arguments)...);
}

/// `relay' of a function that is known by its type alone, `F', and that `call' calls. An adapter calls its functions this
/// way: for the ABI of MSVC clang 23.1.3 ends on the address of a virtual function of another module that answers a class.
template <class R, class F, class Call, class... A> R relay_as(Call&& call, A&&... arguments) {
    return Relay<R, typename decltype(declared(std::declval<F>()))::type>::by(std::forward<Call>(call),
                                                                            std::forward<A>(arguments)...);
}

}  // namespace openidl
