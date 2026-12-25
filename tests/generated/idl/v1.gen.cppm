export module acme.v1;
import std;
import openidl;
#line 2 "idl/v1.cppm"
import std;
export namespace acme {
struct Size { int width = 0; };
struct Log {
    virtual ~Log() = default;
    virtual void line(const std::string& text) = 0;
};
struct Shape {
    virtual ~Shape() = default;
    virtual Size size() const = 0;
    virtual std::string describe(const Size& at, Log& log) = 0;
};
}

// openidl-gen 0.2.1: what follows is generated from the declarations above; do not edit.
#line 21 "idl/v1.gen.cppm"
namespace acme::openidl_generated {
struct Log_proxy final : ::acme::Log {
    ::openidl::Reference openidl_ref_;
    Log_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Log_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void(const std::string& text);
    using openidl_r1 = decltype(std::declval<::acme::Log&>().line(::openidl::argument<openidl_f1, 0>()));
    auto line(const std::string& text) -> openidl_r1 override;
};
}
namespace acme::openidl_generated {
struct Shape_proxy final : ::acme::Shape {
    ::openidl::Reference openidl_ref_;
    Shape_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Shape_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void();
    using openidl_r1 = decltype(std::declval<const ::acme::Shape&>().size());
    auto size() const -> openidl_r1 override;
    using openidl_f2 = void(const Size& at, Log& log);
    using openidl_r2 = decltype(std::declval<::acme::Shape&>().describe(::openidl::argument<openidl_f2, 0>(), ::openidl::argument<openidl_f2, 1>()));
    auto describe(const Size& at, Log& log) -> openidl_r2 override;
};
}
namespace acme::openidl_generated {
template <class Openidl_to> struct Log_root : ::acme::Log {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Log_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Log_f1 = void(const std::string& text);
using Log_r1 = decltype(std::declval<::acme::Log&>().line(::openidl::argument<Log_f1, 0>()));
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
template <class Openidl_to> using Log_from = Log_from1<Log_root<Openidl_to>, Log_kind1<Openidl_to>>;
}
namespace acme::openidl_generated {
template <class Openidl_to> struct Shape_root : ::acme::Shape {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Shape_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Shape_f1 = void();
using Shape_r1 = decltype(std::declval<const ::acme::Shape&>().size());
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
using Shape_r2 = decltype(std::declval<::acme::Shape&>().describe(::openidl::argument<Shape_f2, 0>(), ::openidl::argument<Shape_f2, 1>()));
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
template <class Openidl_to> using Shape_from = Shape_from2<Shape_from1<Shape_root<Openidl_to>, Shape_kind1<Openidl_to>>, Shape_kind2<Openidl_to>>;
}
template <> struct openidl::Value<::acme::Size> {
    static constexpr std::string_view name = "acme::Size";
    static constexpr auto fields = std::tuple{ &::acme::Size::width };
    static constexpr std::array<std::string_view, 1> names{ "width" };
};
template <> struct openidl::Functions<::acme::Log> {
    using Proxy_ = ::acme::openidl_generated::Log_proxy;
    static constexpr std::string_view name = "acme::Log";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "line", false, false },
    };
};
template <> struct openidl::Functions<::acme::Shape> {
    using Proxy_ = ::acme::openidl_generated::Shape_proxy;
    static constexpr std::string_view name = "acme::Shape";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "size", true, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "describe", false, false },
    };
};
template <> struct openidl::Interface<::acme::Log> {
    using Proxy = ::acme::openidl_generated::Log_proxy;
    static constexpr const char* name = "acme::Log";
    template <class Openidl_to> using From = ::acme::openidl_generated::Log_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::acme::Log>.data();
    static constexpr std::array<std::string_view, 1> blocks{ "acme::Log" };
    static constexpr std::uint32_t layout[] = {
        0u,
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
template <> struct openidl::Interface<::acme::Shape> {
    using Proxy = ::acme::openidl_generated::Shape_proxy;
    static constexpr const char* name = "acme::Shape";
    template <class Openidl_to> using From = ::acme::openidl_generated::Shape_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::acme::Shape, ::acme::Log, ::acme::Size>.data();
    static constexpr std::array<std::string_view, 3> blocks{ "acme::Shape", "acme::Log", "acme::Size" };
    static constexpr std::uint32_t layout[] = {
        0u,
        0u,
        static_cast<std::uint32_t>(sizeof(::acme::Size)), static_cast<std::uint32_t>(alignof(::acme::Size)),
        static_cast<std::uint32_t>(__builtin_offsetof(::acme::Size, width)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
auto ::acme::openidl_generated::Log_proxy::line(const std::string& text) -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1, text);
}
void openidl::Interface<::acme::Log>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::acme::Log*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.line(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("acme::Log", function);
    }
}
auto ::acme::openidl_generated::Shape_proxy::size() const -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1);
}
auto ::acme::openidl_generated::Shape_proxy::describe(const Size& at, Log& log) -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, at, log);
}
void openidl::Interface<::acme::Shape>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::acme::Shape*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.size(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.describe(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("acme::Shape", function);
    }
}
