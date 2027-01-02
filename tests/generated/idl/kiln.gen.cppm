// Each pattern and each note of SPEC 3.4, and the values an interface as members has.
export module acme.kiln;
import std;
import openidl.members;
#line 3 "idl/kiln.cppm"
import std;
import openidl.members;
export namespace acme {
enum class Stage { off, heating, holding, cooling };
enum class Fault : std::int8_t { none, door = -3, element = 9 };
struct Inside {
    /*[[=openidl::summary("degrees Celsius; \"inside\", not [[outside]]")]]*/ double celsius = 0;
    openidl::Instant when{};
};
struct Program {
    /*[[=openidl::summary("degrees Celsius")]]*/ double celsius = 0;
    double minutes = 0;
};
struct Runs {
    Stage stage{};
    std::optional<Fault> fault;
    std::array<std::uint16_t, 2> windings{};
    openidl::Bounded<char, 24> says{ std::string_view("nothing yet") };
};
struct Transfer { openidl::Data write; openidl::Room read; };

/* A pin is an object of its own. */
template <class Side>
struct /*[[=openidl::interface("example.org/pin", 1)]]*/ Pin {
    /*[[=openidl::summary("high or low, where it goes out"), =openidl::reversible]]*/
    typename Side::template State<bool> high;
    /*[[=openidl::summary("it has changed")]]*/ typename Side::template Samples<bool> changed;
};
template <class Side>
struct /*[[=openidl::interface("example.org/kiln", 1)]]*/ Kiln {
    /*[[=openidl::summary("the temperature inside, once a second")]]*/
    typename Side::template Samples<Inside> inside;
    /*[[=openidl::summary("heats to so much and holds it so long"), =openidl::external,
      =openidl::carried_out]]*/
    typename Side::template State<Program> program;
    /*[[=openidl::summary("what it does now")]]*/
    Side::template State<Runs> runs;
    /*[[=openidl::summary("its memory of firings: who fired, and when"), =openidl::named]]*/
    typename Side::template Exchange<Transfer, void> reads;
    /*[[=openidl::summary("replaces its program"), =openidl::irreversible]]*/
    typename Side::template Exchange<Transfer, std::uint32_t, 1> writes;
    /*[[=openidl::summary("a contact on its back, by its number")]]*/
    typename Side::template Gives<std::uint32_t, Pin, 2> contacts;
    /*[[=openidl::summary("its console"), =openidl::reversible]]*/
    Side::Bytes console;
    int not_a_member = 0;
};
}

// openidl-gen 0.3.0: what follows is generated from the declarations above; do not edit.
#line 57 "idl/kiln.gen.cppm"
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
template <> struct openidl::Enumeration<::acme::Fault> {
    static constexpr std::string_view name = "acme::Fault";
    static constexpr std::array<::acme::Fault, 3> values{ ::acme::Fault::none, ::acme::Fault::door, ::acme::Fault::element };
    static constexpr std::array<std::string_view, 3> names{ "none", "door", "element" };
};
template <> struct openidl::Value<::acme::Runs> {
    static constexpr std::string_view name = "acme::Runs";
    static constexpr auto fields = std::tuple{ &::acme::Runs::stage, &::acme::Runs::fault, &::acme::Runs::windings, &::acme::Runs::says };
    static constexpr std::array<std::string_view, 4> names{ "stage", "fault", "windings", "says" };
};
template <> struct openidl::Value<::acme::Transfer> {
    static constexpr std::string_view name = "acme::Transfer";
    static constexpr auto fields = std::tuple{ &::acme::Transfer::write, &::acme::Transfer::read };
    static constexpr std::array<std::string_view, 2> names{ "write", "read" };
};
template <class Side> struct openidl::Members<::acme::Pin<Side>> {
    static constexpr std::string_view name = "example.org/pin";
    static constexpr std::uint32_t version = 1;
    static constexpr auto at = std::tuple{ &::acme::Pin<Side>::high, &::acme::Pin<Side>::changed };
    static constexpr std::array<::openidl::Member, 2> list{{
        { "high", "high or low, where it goes out", ::openidl::Pattern::state, ::openidl::Effect::reversible, false, false },
        { "changed", "it has changed", ::openidl::Pattern::samples, ::openidl::Effect::read, false, false },
    }};
    static constexpr std::array<::openidl::Field, 0> fields{{
    }};
    static constexpr std::string_view description =
        "members example.org/pin@1\n"
        "  0 State<bool> high reversible\n"
        "  1 Samples<bool> changed\n";
};
static_assert(::openidl::width_of<decltype(::acme::Pin<::openidl::Here>::high)>() == 1, "openidl: an integer of high has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Pin<::openidl::Here>::changed)>() == 1, "openidl: an integer of changed has another width here than in its description: state it, as std::int32_t does");
template <class Side> struct openidl::Members<::acme::Kiln<Side>> {
    static constexpr std::string_view name = "example.org/kiln";
    static constexpr std::uint32_t version = 1;
    static constexpr auto at = std::tuple{ &::acme::Kiln<Side>::inside, &::acme::Kiln<Side>::program, &::acme::Kiln<Side>::runs, &::acme::Kiln<Side>::reads, &::acme::Kiln<Side>::writes, &::acme::Kiln<Side>::contacts, &::acme::Kiln<Side>::console };
    static constexpr std::array<::openidl::Member, 7> list{{
        { "inside", "the temperature inside, once a second", ::openidl::Pattern::samples, ::openidl::Effect::read, false, false },
        { "program", "heats to so much and holds it so long", ::openidl::Pattern::state, ::openidl::Effect::external, false, true },
        { "runs", "what it does now", ::openidl::Pattern::state, ::openidl::Effect::read, false, false },
        { "reads", "its memory of firings: who fired, and when", ::openidl::Pattern::exchange, ::openidl::Effect::read, true, false },
        { "writes", "replaces its program", ::openidl::Pattern::exchange, ::openidl::Effect::irreversible, false, false },
        { "contacts", "a contact on its back, by its number", ::openidl::Pattern::gives, ::openidl::Effect::read, false, false },
        { "console", "its console", ::openidl::Pattern::bytes, ::openidl::Effect::reversible, false, false },
    }};
    static constexpr std::array<::openidl::Field, 2> fields{{
        { "acme::Inside", "celsius", "degrees Celsius; \"inside\", not [[outside]]" },
        { "acme::Program", "celsius", "degrees Celsius" },
    }};
    static constexpr std::string_view description =
        "members example.org/kiln@1\n"
        "  0 Samples<acme::Inside> inside\n"
        "  1 State<acme::Program> program external carried out\n"
        "  2 State<acme::Runs> runs\n"
        "  3 Exchange<acme::Transfer, void, 4> reads named\n"
        "  4 Exchange<acme::Transfer, std::uint32_t, 1> writes irreversible\n"
        "  5 Gives<std::uint32_t, example.org/pin@1, 2> contacts\n"
        "  6 Bytes console reversible\n"
        "enum acme::Fault std::int8_t\n"
        "  none = 0\n"
        "  door = -3\n"
        "  element = 9\n"
        "enum acme::Stage std::int32_t\n"
        "  off = 0\n"
        "  heating = 1\n"
        "  holding = 2\n"
        "  cooling = 3\n"
        "members example.org/pin@1\n"
        "  0 State<bool> high reversible\n"
        "  1 Samples<bool> changed\n"
        "value acme::Inside\n"
        "  double celsius\n"
        "  openidl::Instant when\n"
        "value acme::Program\n"
        "  double celsius\n"
        "  double minutes\n"
        "value acme::Runs\n"
        "  acme::Stage stage\n"
        "  std::optional<acme::Fault> fault\n"
        "  std::array<std::uint16_t, 2> windings\n"
        "  openidl::Bounded<char, 24> says\n"
        "value acme::Transfer\n"
        "  openidl::Data write\n"
        "  openidl::Room read\n";
};
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::inside)>() == 16, "openidl: an integer of inside has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::program)>() == 16, "openidl: an integer of program has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::runs)>() == 38, "openidl: an integer of runs has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::reads)>() == 24, "openidl: an integer of reads has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::writes)>() == 28, "openidl: an integer of writes has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::contacts)>() == 4, "openidl: an integer of contacts has another width here than in its description: state it, as std::int32_t does");
static_assert(::openidl::width_of<decltype(::acme::Kiln<::openidl::Here>::console)>() == 0, "openidl: an integer of console has another width here than in its description: state it, as std::int32_t does");
