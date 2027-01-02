// The same values in both forms: a class with virtual functions, and members.
export module both;
import std;
import openidl;
import openidl.members;
#line 3 "idl/both.cppm"
import std;
export namespace both {
enum class Colour : std::uint8_t { red, green = 4 };
struct Point { double x = 0; std::int16_t y = 0; };
struct Mark { Point at; Colour colour{}; std::optional<Point> to; std::array<bool, 3> seen{}; std::uint64_t count = 0; char letter = 0; float weight = 0; };
struct Shown {
    virtual ~Shown() = default;
    virtual Mark mark(const Mark& given) = 0;
};
template <class Side> struct /*[[=openidl::interface("both.marks", 2)]]*/ Marks {
    /*[[=openidl::summary("a mark")]]*/ typename Side::template State<Mark> mark;
};
}

// openidl-gen 0.3.0: what follows is generated from the declarations above; do not edit.
#line 23 "idl/both.gen.cppm"
namespace both::openidl_generated {
struct Shown_proxy final : ::both::Shown {
    ::openidl::Reference openidl_ref_;
    Shown_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Shown_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void(const Mark& given);
    using openidl_r1 = decltype(std::declval<::both::Shown&>().mark(::openidl::argument<openidl_f1, 0>()));
    auto mark(const Mark& given) -> openidl_r1 override;
};
}
namespace both::openidl_generated {
template <class Openidl_to> struct Shown_root : ::both::Shown {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Shown_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Shown_f1 = void(const Mark& given);
using Shown_r1 = decltype(std::declval<::both::Shown&>().mark(::openidl::argument<Shown_f1, 0>()));
struct Shown_probe1 { int mark; };
template <class T> struct Shown_lacks1 : T, Shown_probe1 {};
template <class Openidl_to> inline constexpr int Shown_kind1 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Shown_r1>(&Openidl_to::mark, openidl_o, ::openidl::argument<Shown_f1, 0>()); } ? 1
    : requires { &Shown_lacks1<Openidl_to>::mark; } ? 0 : 2;
template <class Openidl_base, int> struct Shown_from1 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Shown_from1<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto mark(const Mark& given) -> Shown_r1 override {
        return ::openidl::relay_as<Shown_r1, decltype(&Openidl_base::earlier::mark)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->mark(std::forward<decltype(openidl_a)>(openidl_a)...); }, given);
    }
};
template <class Openidl_base> struct Shown_from1<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto mark(const Mark& given) -> Shown_r1 override = 0;
};
template <class Openidl_to> using Shown_from = Shown_from1<Shown_root<Openidl_to>, Shown_kind1<Openidl_to>>;
}
template <> struct openidl::Value<::both::Point> {
    static constexpr std::string_view name = "both::Point";
    static constexpr auto fields = std::tuple{ &::both::Point::x, &::both::Point::y };
    static constexpr std::array<std::string_view, 2> names{ "x", "y" };
};
template <> struct openidl::Enumeration<::both::Colour> {
    static constexpr std::string_view name = "both::Colour";
    static constexpr std::array<::both::Colour, 2> values{ ::both::Colour::red, ::both::Colour::green };
    static constexpr std::array<std::string_view, 2> names{ "red", "green" };
};
template <> struct openidl::Value<::both::Mark> {
    static constexpr std::string_view name = "both::Mark";
    static constexpr auto fields = std::tuple{ &::both::Mark::at, &::both::Mark::colour, &::both::Mark::to, &::both::Mark::seen, &::both::Mark::count, &::both::Mark::letter, &::both::Mark::weight };
    static constexpr std::array<std::string_view, 7> names{ "at", "colour", "to", "seen", "count", "letter", "weight" };
};
template <> struct openidl::Functions<::both::Shown> {
    using Proxy_ = ::both::openidl_generated::Shown_proxy;
    static constexpr std::string_view name = "both::Shown";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "mark", false, false },
    };
};
template <> struct openidl::Interface<::both::Shown> {
    using Proxy = ::both::openidl_generated::Shown_proxy;
    static constexpr const char* name = "both::Shown";
    template <class Openidl_to> using From = ::both::openidl_generated::Shown_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::both::Shown, ::both::Colour, ::both::Mark, ::both::Point>.data();
    static constexpr std::array<std::string_view, 4> blocks{ "both::Shown", "both::Colour", "both::Mark", "both::Point" };
    static constexpr std::uint32_t layout[] = {
        0u,
        static_cast<std::uint32_t>(sizeof(::both::Mark)), static_cast<std::uint32_t>(alignof(::both::Mark)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, at)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, colour)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, to)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, seen)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, count)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, letter)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Mark, weight)),
        static_cast<std::uint32_t>(sizeof(::both::Point)), static_cast<std::uint32_t>(alignof(::both::Point)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Point, x)),
        static_cast<std::uint32_t>(__builtin_offsetof(::both::Point, y)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
template <class Side> struct openidl::Members<::both::Marks<Side>> {
    static constexpr std::string_view name = "both.marks";
    static constexpr std::uint32_t version = 2;
    static constexpr auto at = std::tuple{ &::both::Marks<Side>::mark };
    static constexpr std::array<::openidl::Member, 1> list{{
        { "mark", "a mark", ::openidl::Pattern::state, ::openidl::Effect::read, false, false },
    }};
    static constexpr std::array<::openidl::Field, 0> fields{{
    }};
    static constexpr std::string_view description =
        "members both.marks@2\n"
        "  0 State<both::Mark> mark\n"
        "enum both::Colour std::uint8_t\n"
        "  red = 0\n"
        "  green = 4\n"
        "value both::Mark\n"
        "  both::Point at\n"
        "  both::Colour colour\n"
        "  std::optional<both::Point> to\n"
        "  std::array<bool, 3> seen\n"
        "  std::uint64_t count\n"
        "  char letter\n"
        "  float weight\n"
        "value both::Point\n"
        "  double x\n"
        "  std::int16_t y\n";
};
static_assert(::openidl::width_of<decltype(::both::Marks<::openidl::Here>::mark)>() == 38, "openidl: an integer of mark has another width here than in its description: state it, as std::int32_t does");
auto ::both::openidl_generated::Shown_proxy::mark(const Mark& given) -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1, given);
}
void openidl::Interface<::both::Shown>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::both::Shown*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.mark(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("both::Shown", function);
    }
}
