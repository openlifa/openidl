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

// openidl-gen 0.2.0: what follows is generated from the declarations above; do not edit.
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
