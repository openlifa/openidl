// acme.v1 as a later version of it: a field and two functions added at the end.
// Its namespace differs so that one program holds both; the tests compare the
// descriptions with `acme2' read as `acme'.
export module acme.v2;
import std;
import openidl;
#line 5 "idl/v2.cppm"
import std;
export namespace acme2 {
struct Size { int width = 0; int height = 7; };
struct Log {
    virtual ~Log() = default;
    virtual void line(const std::string& text) = 0;
    virtual void warn(const std::string& text) { line("warning: " + text); }
};
struct Shape {
    virtual ~Shape() = default;
    virtual Size size() const = 0;
    virtual std::string describe(const Size& at, Log& log) = 0;
    virtual int sides() const { return 4; }
};
}

// openidl-gen 0.2.1: what follows is generated from the declarations above; do not edit.
#line 26 "idl/v2.gen.cppm"
namespace acme2::openidl_generated {
struct Log_proxy final : ::acme2::Log {
    ::openidl::Reference openidl_ref_;
    Log_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Log_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void(const std::string& text);
    using openidl_r1 = decltype(std::declval<::acme2::Log&>().line(::openidl::argument<openidl_f1, 0>()));
    auto line(const std::string& text) -> openidl_r1 override;
    using openidl_f2 = void(const std::string& text);
    using openidl_r2 = decltype(std::declval<::acme2::Log&>().warn(::openidl::argument<openidl_f2, 0>()));
    auto warn(const std::string& text) -> openidl_r2 override;
};
}
namespace acme2::openidl_generated {
struct Shape_proxy final : ::acme2::Shape {
    ::openidl::Reference openidl_ref_;
    Shape_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Shape_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void();
    using openidl_r1 = decltype(std::declval<const ::acme2::Shape&>().size());
    auto size() const -> openidl_r1 override;
    using openidl_f2 = void(const Size& at, Log& log);
    using openidl_r2 = decltype(std::declval<::acme2::Shape&>().describe(::openidl::argument<openidl_f2, 0>(), ::openidl::argument<openidl_f2, 1>()));
    auto describe(const Size& at, Log& log) -> openidl_r2 override;
    using openidl_f3 = void();
    using openidl_r3 = decltype(std::declval<const ::acme2::Shape&>().sides());
    auto sides() const -> openidl_r3 override;
};
}
namespace acme2::openidl_generated {
template <class Openidl_to> struct Log_root : ::acme2::Log {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Log_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Log_f1 = void(const std::string& text);
using Log_r1 = decltype(std::declval<::acme2::Log&>().line(::openidl::argument<Log_f1, 0>()));
struct Log_probe1 { int line; };
template <class T> struct Log_lacks1 : T, Log_probe1 {};
template <class Openidl_to> inline constexpr int Log_kind1 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Log_r1>(&Openidl_to::line, openidl_o, ::openidl::argument<Log_f1, 0>()); } ? 1
    : requires { &Log_lacks1<Openidl_to>::line; } ? 0 : 2;
template <class Openidl_base, int> struct Log_from1 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Log_from1<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto line(const std::string& text) -> Log_r1 override {
        return ::openidl::relay_as<Log_r1, decltype(&Openidl_base::earlier::line)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->line(std::forward<decltype(openidl_a)>(openidl_a)...); }, text);
    }
};
template <class Openidl_base> struct Log_from1<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto line(const std::string& text) -> Log_r1 override = 0;
};
using Log_f2 = void(const std::string& text);
using Log_r2 = decltype(std::declval<::acme2::Log&>().warn(::openidl::argument<Log_f2, 0>()));
struct Log_probe2 { int warn; };
template <class T> struct Log_lacks2 : T, Log_probe2 {};
template <class Openidl_to> inline constexpr int Log_kind2 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Log_r2>(&Openidl_to::warn, openidl_o, ::openidl::argument<Log_f2, 0>()); } ? 1
    : requires { &Log_lacks2<Openidl_to>::warn; } ? 0 : 2;
template <class Openidl_base, int> struct Log_from2 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Log_from2<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto warn(const std::string& text) -> Log_r2 override {
        return ::openidl::relay_as<Log_r2, decltype(&Openidl_base::earlier::warn)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->warn(std::forward<decltype(openidl_a)>(openidl_a)...); }, text);
    }
};
template <class Openidl_base> struct Log_from2<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto warn(const std::string& text) -> Log_r2 override = 0;
};
template <class Openidl_to> using Log_from = Log_from2<Log_from1<Log_root<Openidl_to>, Log_kind1<Openidl_to>>, Log_kind2<Openidl_to>>;
}
namespace acme2::openidl_generated {
template <class Openidl_to> struct Shape_root : ::acme2::Shape {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Shape_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Shape_f1 = void();
using Shape_r1 = decltype(std::declval<const ::acme2::Shape&>().size());
struct Shape_probe1 { int size; };
template <class T> struct Shape_lacks1 : T, Shape_probe1 {};
template <class Openidl_to> inline constexpr int Shape_kind1 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r1>(&Openidl_to::size, openidl_o); } ? 1
    : requires { &Shape_lacks1<Openidl_to>::size; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from1 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from1<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto size() const -> Shape_r1 override {
        return ::openidl::relay_as<Shape_r1, decltype(&Openidl_base::earlier::size)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->size(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Shape_from1<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto size() const -> Shape_r1 override = 0;
};
using Shape_f2 = void(const Size& at, Log& log);
using Shape_r2 = decltype(std::declval<::acme2::Shape&>().describe(::openidl::argument<Shape_f2, 0>(), ::openidl::argument<Shape_f2, 1>()));
struct Shape_probe2 { int describe; };
template <class T> struct Shape_lacks2 : T, Shape_probe2 {};
template <class Openidl_to> inline constexpr int Shape_kind2 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r2>(&Openidl_to::describe, openidl_o, ::openidl::argument<Shape_f2, 0>(), ::openidl::argument<Shape_f2, 1>()); } ? 1
    : requires { &Shape_lacks2<Openidl_to>::describe; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from2 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from2<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto describe(const Size& at, Log& log) -> Shape_r2 override {
        return ::openidl::relay_as<Shape_r2, decltype(&Openidl_base::earlier::describe)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->describe(std::forward<decltype(openidl_a)>(openidl_a)...); }, at, log);
    }
};
template <class Openidl_base> struct Shape_from2<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto describe(const Size& at, Log& log) -> Shape_r2 override = 0;
};
using Shape_f3 = void();
using Shape_r3 = decltype(std::declval<const ::acme2::Shape&>().sides());
struct Shape_probe3 { int sides; };
template <class T> struct Shape_lacks3 : T, Shape_probe3 {};
template <class Openidl_to> inline constexpr int Shape_kind3 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r3>(&Openidl_to::sides, openidl_o); } ? 1
    : requires { &Shape_lacks3<Openidl_to>::sides; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from3 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from3<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto sides() const -> Shape_r3 override {
        return ::openidl::relay_as<Shape_r3, decltype(&Openidl_base::earlier::sides)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->sides(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Shape_from3<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto sides() const -> Shape_r3 override = 0;
};
template <class Openidl_to> using Shape_from = Shape_from3<Shape_from2<Shape_from1<Shape_root<Openidl_to>, Shape_kind1<Openidl_to>>, Shape_kind2<Openidl_to>>, Shape_kind3<Openidl_to>>;
}
template <> struct openidl::Value<::acme2::Size> {
    static constexpr std::string_view name = "acme2::Size";
    static constexpr auto fields = std::tuple{ &::acme2::Size::width, &::acme2::Size::height };
    static constexpr std::array<std::string_view, 2> names{ "width", "height" };
};
template <> struct openidl::Functions<::acme2::Log> {
    using Proxy_ = ::acme2::openidl_generated::Log_proxy;
    static constexpr std::string_view name = "acme2::Log";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "line", false, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "warn", false, true },
    };
};
template <> struct openidl::Functions<::acme2::Shape> {
    using Proxy_ = ::acme2::openidl_generated::Shape_proxy;
    static constexpr std::string_view name = "acme2::Shape";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "size", true, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "describe", false, false },
        ::openidl::Function<Proxy_::openidl_r3, Proxy_::openidl_f3>{ "sides", true, true },
    };
};
template <> struct openidl::Interface<::acme2::Log> {
    using Proxy = ::acme2::openidl_generated::Log_proxy;
    static constexpr const char* name = "acme2::Log";
    template <class Openidl_to> using From = ::acme2::openidl_generated::Log_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::acme2::Log>.data();
    static constexpr std::array<std::string_view, 1> blocks{ "acme2::Log" };
    static constexpr std::uint32_t layout[] = {
        0u,
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
template <> struct openidl::Interface<::acme2::Shape> {
    using Proxy = ::acme2::openidl_generated::Shape_proxy;
    static constexpr const char* name = "acme2::Shape";
    template <class Openidl_to> using From = ::acme2::openidl_generated::Shape_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::acme2::Shape, ::acme2::Log, ::acme2::Size>.data();
    static constexpr std::array<std::string_view, 3> blocks{ "acme2::Shape", "acme2::Log", "acme2::Size" };
    static constexpr std::uint32_t layout[] = {
        0u,
        0u,
        static_cast<std::uint32_t>(sizeof(::acme2::Size)), static_cast<std::uint32_t>(alignof(::acme2::Size)),
        static_cast<std::uint32_t>(__builtin_offsetof(::acme2::Size, width)),
        static_cast<std::uint32_t>(__builtin_offsetof(::acme2::Size, height)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
auto ::acme2::openidl_generated::Log_proxy::line(const std::string& text) -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1, text);
}
auto ::acme2::openidl_generated::Log_proxy::warn(const std::string& text) -> openidl_r2 {
    if (openidl_ref_.side().common("acme2::Log", 2) < 2) return ::acme2::Log::warn(static_cast<decltype(text)&&>(text));
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, text);
}
void openidl::Interface<::acme2::Log>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::acme2::Log*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.line(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.warn(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("acme2::Log", function);
    }
}
auto ::acme2::openidl_generated::Shape_proxy::size() const -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1);
}
auto ::acme2::openidl_generated::Shape_proxy::describe(const Size& at, Log& log) -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, at, log);
}
auto ::acme2::openidl_generated::Shape_proxy::sides() const -> openidl_r3 {
    if (openidl_ref_.side().common("acme2::Shape", 3) < 3) return ::acme2::Shape::sides();
    return ::openidl::invoke<openidl_r3, openidl_f3>(openidl_ref_, 3);
}
void openidl::Interface<::acme2::Shape>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::acme2::Shape*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.size(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.describe(static_cast<decltype(a)&&>(a)...); }); return;
    case 3: ::openidl::serve<Proxy::openidl_r3, Proxy::openidl_f3>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.sides(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("acme2::Shape", function);
    }
}
