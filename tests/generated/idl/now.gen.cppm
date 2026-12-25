// The current form of an interface whose earlier form is `acme.then': `scaled' takes and answers other integers, and
// `added' is new.
export module acme.now;
import std;
import openidl;
#line 4 "idl/now.cppm"
import std;
export namespace now {
enum class Kind : std::uint8_t { round, square };
struct Size { int width = 0; std::vector<std::string> tags; std::optional<Kind> kind; };
struct Log {
    virtual ~Log() = default;
    virtual void line(const std::string& text) = 0;
};
struct Shape {
    virtual ~Shape() = default;
    virtual Size size() const = 0;
    virtual std::string describe(const Size& at, Log& log) = 0;
    virtual std::int64_t scaled(std::int64_t by) const = 0;
    virtual int sides() const { return 4; }
    virtual int added() const { return 9; }
    virtual int renumbered() const { return 1; }
};
}

// openidl-gen 0.2.1: what follows is generated from the declarations above; do not edit.
#line 28 "idl/now.gen.cppm"
namespace now::openidl_generated {
struct Log_proxy final : ::now::Log {
    ::openidl::Reference openidl_ref_;
    Log_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Log_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void(const std::string& text);
    using openidl_r1 = decltype(std::declval<::now::Log&>().line(::openidl::argument<openidl_f1, 0>()));
    auto line(const std::string& text) -> openidl_r1 override;
};
}
namespace now::openidl_generated {
struct Shape_proxy final : ::now::Shape {
    ::openidl::Reference openidl_ref_;
    Shape_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Shape_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void();
    using openidl_r1 = decltype(std::declval<const ::now::Shape&>().size());
    auto size() const -> openidl_r1 override;
    using openidl_f2 = void(const Size& at, Log& log);
    using openidl_r2 = decltype(std::declval<::now::Shape&>().describe(::openidl::argument<openidl_f2, 0>(), ::openidl::argument<openidl_f2, 1>()));
    auto describe(const Size& at, Log& log) -> openidl_r2 override;
    using openidl_f3 = void(std::int64_t by);
    using openidl_r3 = decltype(std::declval<const ::now::Shape&>().scaled(::openidl::argument<openidl_f3, 0>()));
    auto scaled(std::int64_t by) const -> openidl_r3 override;
    using openidl_f4 = void();
    using openidl_r4 = decltype(std::declval<const ::now::Shape&>().sides());
    auto sides() const -> openidl_r4 override;
    using openidl_f5 = void();
    using openidl_r5 = decltype(std::declval<const ::now::Shape&>().added());
    auto added() const -> openidl_r5 override;
    using openidl_f6 = void();
    using openidl_r6 = decltype(std::declval<const ::now::Shape&>().renumbered());
    auto renumbered() const -> openidl_r6 override;
};
}
namespace now::openidl_generated {
template <class Openidl_to> struct Log_root : ::now::Log {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Log_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Log_f1 = void(const std::string& text);
using Log_r1 = decltype(std::declval<::now::Log&>().line(::openidl::argument<Log_f1, 0>()));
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
namespace now::openidl_generated {
template <class Openidl_to> struct Shape_root : ::now::Shape {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Shape_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Shape_f1 = void();
using Shape_r1 = decltype(std::declval<const ::now::Shape&>().size());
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
using Shape_r2 = decltype(std::declval<::now::Shape&>().describe(::openidl::argument<Shape_f2, 0>(), ::openidl::argument<Shape_f2, 1>()));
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
using Shape_f3 = void(std::int64_t by);
using Shape_r3 = decltype(std::declval<const ::now::Shape&>().scaled(::openidl::argument<Shape_f3, 0>()));
struct Shape_probe3 { int scaled; };
template <class T> struct Shape_lacks3 : T, Shape_probe3 {};
template <class Openidl_to> inline constexpr int Shape_kind3 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r3>(&Openidl_to::scaled, openidl_o, ::openidl::argument<Shape_f3, 0>()); } ? 1
    : requires { &Shape_lacks3<Openidl_to>::scaled; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from3 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from3<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto scaled(std::int64_t by) const -> Shape_r3 override {
        return ::openidl::relay_as<Shape_r3, decltype(&Openidl_base::earlier::scaled)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->scaled(std::forward<decltype(openidl_a)>(openidl_a)...); }, by);
    }
};
template <class Openidl_base> struct Shape_from3<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto scaled(std::int64_t by) const -> Shape_r3 override = 0;
};
using Shape_f4 = void();
using Shape_r4 = decltype(std::declval<const ::now::Shape&>().sides());
struct Shape_probe4 { int sides; };
template <class T> struct Shape_lacks4 : T, Shape_probe4 {};
template <class Openidl_to> inline constexpr int Shape_kind4 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r4>(&Openidl_to::sides, openidl_o); } ? 1
    : requires { &Shape_lacks4<Openidl_to>::sides; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from4 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from4<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto sides() const -> Shape_r4 override {
        return ::openidl::relay_as<Shape_r4, decltype(&Openidl_base::earlier::sides)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->sides(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Shape_from4<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto sides() const -> Shape_r4 override = 0;
};
using Shape_f5 = void();
using Shape_r5 = decltype(std::declval<const ::now::Shape&>().added());
struct Shape_probe5 { int added; };
template <class T> struct Shape_lacks5 : T, Shape_probe5 {};
template <class Openidl_to> inline constexpr int Shape_kind5 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r5>(&Openidl_to::added, openidl_o); } ? 1
    : requires { &Shape_lacks5<Openidl_to>::added; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from5 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from5<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto added() const -> Shape_r5 override {
        return ::openidl::relay_as<Shape_r5, decltype(&Openidl_base::earlier::added)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->added(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Shape_from5<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto added() const -> Shape_r5 override = 0;
};
using Shape_f6 = void();
using Shape_r6 = decltype(std::declval<const ::now::Shape&>().renumbered());
struct Shape_probe6 { int renumbered; };
template <class T> struct Shape_lacks6 : T, Shape_probe6 {};
template <class Openidl_to> inline constexpr int Shape_kind6 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shape_r6>(&Openidl_to::renumbered, openidl_o); } ? 1
    : requires { &Shape_lacks6<Openidl_to>::renumbered; } ? 0 : 2;
template <class Openidl_base, int> struct Shape_from6 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shape_from6<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto renumbered() const -> Shape_r6 override {
        return ::openidl::relay_as<Shape_r6, decltype(&Openidl_base::earlier::renumbered)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->renumbered(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Shape_from6<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto renumbered() const -> Shape_r6 override = 0;
};
template <class Openidl_to> using Shape_from = Shape_from6<Shape_from5<Shape_from4<Shape_from3<Shape_from2<Shape_from1<Shape_root<Openidl_to>, Shape_kind1<Openidl_to>>, Shape_kind2<Openidl_to>>, Shape_kind3<Openidl_to>>, Shape_kind4<Openidl_to>>, Shape_kind5<Openidl_to>>, Shape_kind6<Openidl_to>>;
}
template <> struct openidl::Enumeration<::now::Kind> {
    static constexpr std::string_view name = "now::Kind";
    static constexpr std::array<::now::Kind, 2> values{ ::now::Kind::round, ::now::Kind::square };
    static constexpr std::array<std::string_view, 2> names{ "round", "square" };
};
template <> struct openidl::Value<::now::Size> {
    static constexpr std::string_view name = "now::Size";
    static constexpr auto fields = std::tuple{ &::now::Size::width, &::now::Size::tags, &::now::Size::kind };
    static constexpr std::array<std::string_view, 3> names{ "width", "tags", "kind" };
};
template <> struct openidl::Functions<::now::Log> {
    using Proxy_ = ::now::openidl_generated::Log_proxy;
    static constexpr std::string_view name = "now::Log";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "line", false, false },
    };
};
template <> struct openidl::Functions<::now::Shape> {
    using Proxy_ = ::now::openidl_generated::Shape_proxy;
    static constexpr std::string_view name = "now::Shape";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "size", true, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "describe", false, false },
        ::openidl::Function<Proxy_::openidl_r3, Proxy_::openidl_f3>{ "scaled", true, false },
        ::openidl::Function<Proxy_::openidl_r4, Proxy_::openidl_f4>{ "sides", true, true },
        ::openidl::Function<Proxy_::openidl_r5, Proxy_::openidl_f5>{ "added", true, true },
        ::openidl::Function<Proxy_::openidl_r6, Proxy_::openidl_f6>{ "renumbered", true, true },
    };
};
template <> struct openidl::Interface<::now::Log> {
    using Proxy = ::now::openidl_generated::Log_proxy;
    static constexpr const char* name = "now::Log";
    template <class Openidl_to> using From = ::now::openidl_generated::Log_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::now::Log>.data();
    static constexpr std::array<std::string_view, 1> blocks{ "now::Log" };
    static constexpr std::uint32_t layout[] = {
        0u,
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
template <> struct openidl::Interface<::now::Shape> {
    using Proxy = ::now::openidl_generated::Shape_proxy;
    static constexpr const char* name = "now::Shape";
    template <class Openidl_to> using From = ::now::openidl_generated::Shape_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::now::Shape, ::now::Kind, ::now::Log, ::now::Size>.data();
    static constexpr std::array<std::string_view, 4> blocks{ "now::Shape", "now::Kind", "now::Log", "now::Size" };
    static constexpr std::uint32_t layout[] = {
        0u,
        0u,
        static_cast<std::uint32_t>(sizeof(::now::Size)), static_cast<std::uint32_t>(alignof(::now::Size)),
        static_cast<std::uint32_t>(__builtin_offsetof(::now::Size, width)),
        static_cast<std::uint32_t>(__builtin_offsetof(::now::Size, tags)),
        static_cast<std::uint32_t>(__builtin_offsetof(::now::Size, kind)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
auto ::now::openidl_generated::Log_proxy::line(const std::string& text) -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1, text);
}
void openidl::Interface<::now::Log>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::now::Log*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.line(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("now::Log", function);
    }
}
auto ::now::openidl_generated::Shape_proxy::size() const -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1);
}
auto ::now::openidl_generated::Shape_proxy::describe(const Size& at, Log& log) -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, at, log);
}
auto ::now::openidl_generated::Shape_proxy::scaled(std::int64_t by) const -> openidl_r3 {
    return ::openidl::invoke<openidl_r3, openidl_f3>(openidl_ref_, 3, by);
}
auto ::now::openidl_generated::Shape_proxy::sides() const -> openidl_r4 {
    if (openidl_ref_.side().common("now::Shape", 6) < 4) return ::now::Shape::sides();
    return ::openidl::invoke<openidl_r4, openidl_f4>(openidl_ref_, 4);
}
auto ::now::openidl_generated::Shape_proxy::added() const -> openidl_r5 {
    if (openidl_ref_.side().common("now::Shape", 6) < 5) return ::now::Shape::added();
    return ::openidl::invoke<openidl_r5, openidl_f5>(openidl_ref_, 5);
}
auto ::now::openidl_generated::Shape_proxy::renumbered() const -> openidl_r6 {
    if (openidl_ref_.side().common("now::Shape", 6) < 6) return ::now::Shape::renumbered();
    return ::openidl::invoke<openidl_r6, openidl_f6>(openidl_ref_, 6);
}
void openidl::Interface<::now::Shape>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::now::Shape*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.size(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.describe(static_cast<decltype(a)&&>(a)...); }); return;
    case 3: ::openidl::serve<Proxy::openidl_r3, Proxy::openidl_f3>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.scaled(static_cast<decltype(a)&&>(a)...); }); return;
    case 4: ::openidl::serve<Proxy::openidl_r4, Proxy::openidl_f4>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.sides(static_cast<decltype(a)&&>(a)...); }); return;
    case 5: ::openidl::serve<Proxy::openidl_r5, Proxy::openidl_f5>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.added(static_cast<decltype(a)&&>(a)...); }); return;
    case 6: ::openidl::serve<Proxy::openidl_r6, Proxy::openidl_f6>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.renumbered(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("now::Shape", function);
    }
}
