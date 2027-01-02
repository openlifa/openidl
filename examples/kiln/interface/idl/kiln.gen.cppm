export module acme.kiln;
import std;
import openidl.members;
#line 2 "idl/kiln.cppm"
import std;
import openidl.members;
export namespace acme {
enum class Stage { off, heating, holding, cooling };
struct Inside {
    /*[[=openidl::summary("degrees Celsius")]]*/ double celsius = 0;
    openidl::Instant when{};
};
struct Program {
    /*[[=openidl::summary("degrees Celsius, at most 1300")]]*/ double celsius = 0;
    /*[[=openidl::summary("how long it holds them")]]*/ double minutes = 0;
};
template <class Side>
struct /*[[=openidl::interface("example.org/kiln", 1)]]*/ Kiln {
    /*[[=openidl::summary("the temperature inside, once a second")]]*/
    Side::template Samples<Inside> inside;
    /*[[=openidl::summary("heats to so much and holds it so long"), =openidl::external, =openidl::carried_out]]*/
    Side::template State<Program> program;
    /*[[=openidl::summary("what it does now")]]*/
    Side::template State<Stage> stage;
};
}

// openidl-gen 0.3.0: what follows is generated from the declarations above; do not edit.
#line 30 "idl/kiln.gen.cppm"
template <> struct openidl::Value<::acme::Inside> {
    static constexpr std::string_view name = "acme::Inside";
    static constexpr auto fields = std::tuple{ &::acme::Inside::celsius, &::acme::Inside::when };
    static constexpr std::array<std::string_view, 2> names{ "celsius", "when" };
};
template <> struct openidl::Value<::acme::Program> {
    static constexpr std::string_view name = "acme::Program";
    static constexpr auto fields = std::tuple{ &::acme::Program::celsius, &::acme::Program::minutes };
    static constexpr std::array<std::string_view, 2> names{ "celsius", "minutes" };
};
template <> struct openidl::Enumeration<::acme::Stage> {
    static constexpr std::string_view name = "acme::Stage";
    static constexpr std::array<::acme::Stage, 4> values{ ::acme::Stage::off, ::acme::Stage::heating, ::acme::Stage::holding, ::acme::Stage::cooling };
    static constexpr std::array<std::string_view, 4> names{ "off", "heating", "holding", "cooling" };
};
template <class Side> struct openidl::Members<::acme::Kiln<Side>> {
    static constexpr std::string_view name = "example.org/kiln";
    static constexpr std::uint32_t version = 1;
    static constexpr auto at = std::tuple{ &::acme::Kiln<Side>::inside, &::acme::Kiln<Side>::program, &::acme::Kiln<Side>::stage };
    static constexpr std::array<::openidl::Member, 3> list{{
        { "inside", "the temperature inside, once a second", ::openidl::Pattern::samples, ::openidl::Effect::read, false, false },
        { "program", "heats to so much and holds it so long", ::openidl::Pattern::state, ::openidl::Effect::external, false, true },
        { "stage", "what it does now", ::openidl::Pattern::state, ::openidl::Effect::read, false, false },
    }};
    static constexpr std::array<::openidl::Field, 3> fields{{
        { "acme::Inside", "celsius", "degrees Celsius" },
        { "acme::Program", "celsius", "degrees Celsius, at most 1300" },
        { "acme::Program", "minutes", "how long it holds them" },
    }};
    static constexpr std::string_view description =
        "members example.org/kiln@1\n"
        "  0 Samples<acme::Inside> inside\n"
        "  1 State<acme::Program> program external carried out\n"
        "  2 State<acme::Stage> stage\n"
        "enum acme::Stage std::int32_t\n"
        "  off = 0\n"
        "  heating = 1\n"
        "  holding = 2\n"
        "  cooling = 3\n"
        "value acme::Inside\n"
        "  double celsius\n"
        "  openidl::Instant when\n"
        "value acme::Program\n"
        "  double celsius\n"
        "  double minutes\n";
};
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::inside)>() == 16, "openidl: an integer of inside has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::program)>() == 16, "openidl: an integer of program has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::stage)>() == 4, "openidl: an integer of stage has another width here than in its description: state it, as std::int32_t does");
