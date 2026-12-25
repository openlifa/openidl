// Every kind of value of SPEC 3.3, and the forms of a function of 3.2.
module;
export module kinds;
import std;
import openidl;
#line 4 "idl/kinds.cppm"
import std;
import openidl;

export namespace kinds {
using Count = std::size_t;

enum class Colour : std::uint8_t { red, green, blue };
enum class Level : std::int32_t { low = -1, high = 1000000 };

struct Point { double x = 1.5; double y = 0; };
struct Numbers {
    bool flag = true;
    char letter = 'k';
    signed char tiny = -1;
    unsigned char byte = 255;
    short small = -2;
    unsigned medium = 3;
    long long large = -4;
    Count count = 5;
    float ratio = 0.5f;
    double exact = 0.25;
};
struct Tree {
    std::string name;
    std::vector<Tree> branches;
};
struct Everything {
    Numbers numbers;
    Colour colour = Colour::blue;
    Level level = Level::high;
    std::vector<bool> bits;
    std::optional<Point> at;
    std::array<std::int32_t, 3> three{};
    std::map<std::string, Point> named;
    Tree tree;
};

struct Sink {
    virtual ~Sink() = default;
    virtual void put(std::int32_t value) = 0;
    virtual std::int32_t total() const = 0;
};

struct Probe {
    virtual ~Probe() = default;
    virtual Everything echo(const Everything& given) = 0;
    virtual std::int32_t add(std::int32_t, std::int32_t second = 2) const = 0;
    virtual std::string add(const std::string& first, const std::string& second) const = 0;
    virtual void feed(Sink& sink, std::vector<std::int32_t> values) = 0;
    virtual std::int32_t read(const Sink& sink) = 0;
    virtual openidl::Buffer twice(openidl::Buffer memory) = 0;
    virtual void fail(std::int32_t which) = 0;
    virtual std::map<std::string, std::vector<std::optional<Colour>>> nested() const { return {}; }
};
}

// openidl-gen 0.2.0: what follows is generated from the declarations above; do not edit.
#line 65 "idl/kinds.gen.cppm"
namespace kinds::openidl_generated {
struct Sink_proxy final : ::kinds::Sink {
    ::openidl::Reference openidl_ref_;
    Sink_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Sink_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void(std::int32_t value);
    using openidl_r1 = decltype(std::declval<::kinds::Sink&>().put(::openidl::argument<openidl_f1, 0>()));
    auto put(std::int32_t value) -> openidl_r1 override;
    using openidl_f2 = void();
    using openidl_r2 = decltype(std::declval<const ::kinds::Sink&>().total());
    auto total() const -> openidl_r2 override;
};
}
namespace kinds::openidl_generated {
struct Probe_proxy final : ::kinds::Probe {
    ::openidl::Reference openidl_ref_;
    Probe_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Probe_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void(const Everything& given);
    using openidl_r1 = decltype(std::declval<::kinds::Probe&>().echo(::openidl::argument<openidl_f1, 0>()));
    auto echo(const Everything& given) -> openidl_r1 override;
    using openidl_f2 = void(std::int32_t openidl_a0, std::int32_t second);
    using openidl_r2 = decltype(std::declval<const ::kinds::Probe&>().add(::openidl::argument<openidl_f2, 0>(), ::openidl::argument<openidl_f2, 1>()));
    auto add(std::int32_t openidl_a0, std::int32_t second) const -> openidl_r2 override;
    using openidl_f3 = void(const std::string& first, const std::string& second);
    using openidl_r3 = decltype(std::declval<const ::kinds::Probe&>().add(::openidl::argument<openidl_f3, 0>(), ::openidl::argument<openidl_f3, 1>()));
    auto add(const std::string& first, const std::string& second) const -> openidl_r3 override;
    using openidl_f4 = void(Sink& sink, std::vector<std::int32_t> values);
    using openidl_r4 = decltype(std::declval<::kinds::Probe&>().feed(::openidl::argument<openidl_f4, 0>(), ::openidl::argument<openidl_f4, 1>()));
    auto feed(Sink& sink, std::vector<std::int32_t> values) -> openidl_r4 override;
    using openidl_f5 = void(const Sink& sink);
    using openidl_r5 = decltype(std::declval<::kinds::Probe&>().read(::openidl::argument<openidl_f5, 0>()));
    auto read(const Sink& sink) -> openidl_r5 override;
    using openidl_f6 = void(openidl::Buffer memory);
    using openidl_r6 = decltype(std::declval<::kinds::Probe&>().twice(::openidl::argument<openidl_f6, 0>()));
    auto twice(openidl::Buffer memory) -> openidl_r6 override;
    using openidl_f7 = void(std::int32_t which);
    using openidl_r7 = decltype(std::declval<::kinds::Probe&>().fail(::openidl::argument<openidl_f7, 0>()));
    auto fail(std::int32_t which) -> openidl_r7 override;
    using openidl_f8 = void();
    using openidl_r8 = decltype(std::declval<const ::kinds::Probe&>().nested());
    auto nested() const -> openidl_r8 override;
};
}
template <> struct openidl::Value<::kinds::Numbers> {
    static constexpr std::string_view name = "kinds::Numbers";
    static constexpr auto fields = std::tuple{ &::kinds::Numbers::flag, &::kinds::Numbers::letter, &::kinds::Numbers::tiny, &::kinds::Numbers::byte, &::kinds::Numbers::small, &::kinds::Numbers::medium, &::kinds::Numbers::large, &::kinds::Numbers::count, &::kinds::Numbers::ratio, &::kinds::Numbers::exact };
    static constexpr std::array<std::string_view, 10> names{ "flag", "letter", "tiny", "byte", "small", "medium", "large", "count", "ratio", "exact" };
};
template <> struct openidl::Enumeration<::kinds::Colour> {
    static constexpr std::string_view name = "kinds::Colour";
    static constexpr std::array<::kinds::Colour, 3> values{ ::kinds::Colour::red, ::kinds::Colour::green, ::kinds::Colour::blue };
    static constexpr std::array<std::string_view, 3> names{ "red", "green", "blue" };
};
template <> struct openidl::Enumeration<::kinds::Level> {
    static constexpr std::string_view name = "kinds::Level";
    static constexpr std::array<::kinds::Level, 2> values{ ::kinds::Level::low, ::kinds::Level::high };
    static constexpr std::array<std::string_view, 2> names{ "low", "high" };
};
template <> struct openidl::Value<::kinds::Point> {
    static constexpr std::string_view name = "kinds::Point";
    static constexpr auto fields = std::tuple{ &::kinds::Point::x, &::kinds::Point::y };
    static constexpr std::array<std::string_view, 2> names{ "x", "y" };
};
template <> struct openidl::Value<::kinds::Tree> {
    static constexpr std::string_view name = "kinds::Tree";
    static constexpr auto fields = std::tuple{ &::kinds::Tree::name, &::kinds::Tree::branches };
    static constexpr std::array<std::string_view, 2> names{ "name", "branches" };
};
template <> struct openidl::Value<::kinds::Everything> {
    static constexpr std::string_view name = "kinds::Everything";
    static constexpr auto fields = std::tuple{ &::kinds::Everything::numbers, &::kinds::Everything::colour, &::kinds::Everything::level, &::kinds::Everything::bits, &::kinds::Everything::at, &::kinds::Everything::three, &::kinds::Everything::named, &::kinds::Everything::tree };
    static constexpr std::array<std::string_view, 8> names{ "numbers", "colour", "level", "bits", "at", "three", "named", "tree" };
};
template <> struct openidl::Functions<::kinds::Sink> {
    using Proxy_ = ::kinds::openidl_generated::Sink_proxy;
    static constexpr std::string_view name = "kinds::Sink";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "put", false, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "total", true, false },
    };
};
template <> struct openidl::Functions<::kinds::Probe> {
    using Proxy_ = ::kinds::openidl_generated::Probe_proxy;
    static constexpr std::string_view name = "kinds::Probe";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "echo", false, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "add", true, false },
        ::openidl::Function<Proxy_::openidl_r3, Proxy_::openidl_f3>{ "add", true, false },
        ::openidl::Function<Proxy_::openidl_r4, Proxy_::openidl_f4>{ "feed", false, false },
        ::openidl::Function<Proxy_::openidl_r5, Proxy_::openidl_f5>{ "read", false, false },
        ::openidl::Function<Proxy_::openidl_r6, Proxy_::openidl_f6>{ "twice", false, false },
        ::openidl::Function<Proxy_::openidl_r7, Proxy_::openidl_f7>{ "fail", false, false },
        ::openidl::Function<Proxy_::openidl_r8, Proxy_::openidl_f8>{ "nested", true, true },
    };
};
template <> struct openidl::Interface<::kinds::Sink> {
    using Proxy = ::kinds::openidl_generated::Sink_proxy;
    static constexpr const char* name = "kinds::Sink";
    static constexpr const char* description = ::openidl::description<::kinds::Sink>.data();
    static constexpr std::array<std::string_view, 1> blocks{ "kinds::Sink" };
    static constexpr std::uint32_t layout[] = {
        0u,
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
template <> struct openidl::Interface<::kinds::Probe> {
    using Proxy = ::kinds::openidl_generated::Probe_proxy;
    static constexpr const char* name = "kinds::Probe";
    static constexpr const char* description = ::openidl::description<::kinds::Probe, ::kinds::Colour, ::kinds::Level, ::kinds::Sink, ::kinds::Everything, ::kinds::Numbers, ::kinds::Point, ::kinds::Tree>.data();
    static constexpr std::array<std::string_view, 8> blocks{ "kinds::Probe", "kinds::Colour", "kinds::Level", "kinds::Sink", "kinds::Everything", "kinds::Numbers", "kinds::Point", "kinds::Tree" };
    static constexpr std::uint32_t layout[] = {
        0u,
        0u,
        static_cast<std::uint32_t>(sizeof(::kinds::Everything)), static_cast<std::uint32_t>(alignof(::kinds::Everything)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, numbers)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, colour)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, level)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, bits)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, at)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, three)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, named)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Everything, tree)),
        static_cast<std::uint32_t>(sizeof(::kinds::Numbers)), static_cast<std::uint32_t>(alignof(::kinds::Numbers)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, flag)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, letter)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, tiny)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, byte)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, small)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, medium)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, large)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, count)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, ratio)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Numbers, exact)),
        static_cast<std::uint32_t>(sizeof(::kinds::Point)), static_cast<std::uint32_t>(alignof(::kinds::Point)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Point, x)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Point, y)),
        static_cast<std::uint32_t>(sizeof(::kinds::Tree)), static_cast<std::uint32_t>(alignof(::kinds::Tree)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Tree, name)),
        static_cast<std::uint32_t>(__builtin_offsetof(::kinds::Tree, branches)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
auto ::kinds::openidl_generated::Sink_proxy::put(std::int32_t value) -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1, value);
}
auto ::kinds::openidl_generated::Sink_proxy::total() const -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2);
}
void openidl::Interface<::kinds::Sink>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::kinds::Sink*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.put(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.total(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("kinds::Sink", function);
    }
}
auto ::kinds::openidl_generated::Probe_proxy::echo(const Everything& given) -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1, given);
}
auto ::kinds::openidl_generated::Probe_proxy::add(std::int32_t openidl_a0, std::int32_t second) const -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, openidl_a0, second);
}
auto ::kinds::openidl_generated::Probe_proxy::add(const std::string& first, const std::string& second) const -> openidl_r3 {
    return ::openidl::invoke<openidl_r3, openidl_f3>(openidl_ref_, 3, first, second);
}
auto ::kinds::openidl_generated::Probe_proxy::feed(Sink& sink, std::vector<std::int32_t> values) -> openidl_r4 {
    return ::openidl::invoke<openidl_r4, openidl_f4>(openidl_ref_, 4, sink, values);
}
auto ::kinds::openidl_generated::Probe_proxy::read(const Sink& sink) -> openidl_r5 {
    return ::openidl::invoke<openidl_r5, openidl_f5>(openidl_ref_, 5, sink);
}
auto ::kinds::openidl_generated::Probe_proxy::twice(openidl::Buffer memory) -> openidl_r6 {
    return ::openidl::invoke<openidl_r6, openidl_f6>(openidl_ref_, 6, memory);
}
auto ::kinds::openidl_generated::Probe_proxy::fail(std::int32_t which) -> openidl_r7 {
    return ::openidl::invoke<openidl_r7, openidl_f7>(openidl_ref_, 7, which);
}
auto ::kinds::openidl_generated::Probe_proxy::nested() const -> openidl_r8 {
    if (openidl_ref_.side().common("kinds::Probe", 8) < 8) return ::kinds::Probe::nested();
    return ::openidl::invoke<openidl_r8, openidl_f8>(openidl_ref_, 8);
}
void openidl::Interface<::kinds::Probe>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::kinds::Probe*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.echo(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.add(static_cast<decltype(a)&&>(a)...); }); return;
    case 3: ::openidl::serve<Proxy::openidl_r3, Proxy::openidl_f3>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.add(static_cast<decltype(a)&&>(a)...); }); return;
    case 4: ::openidl::serve<Proxy::openidl_r4, Proxy::openidl_f4>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.feed(static_cast<decltype(a)&&>(a)...); }); return;
    case 5: ::openidl::serve<Proxy::openidl_r5, Proxy::openidl_f5>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.read(static_cast<decltype(a)&&>(a)...); }); return;
    case 6: ::openidl::serve<Proxy::openidl_r6, Proxy::openidl_f6>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.twice(static_cast<decltype(a)&&>(a)...); }); return;
    case 7: ::openidl::serve<Proxy::openidl_r7, Proxy::openidl_f7>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.fail(static_cast<decltype(a)&&>(a)...); }); return;
    case 8: ::openidl::serve<Proxy::openidl_r8, Proxy::openidl_f8>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.nested(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("kinds::Probe", function);
    }
}
