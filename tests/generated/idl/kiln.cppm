// Each pattern and each note of SPEC 3.4, and the values an interface as members has.
export module acme.kiln;
import std;
import openidl.members;
export namespace acme {
enum class Stage { off, heating, holding, cooling };
enum class Fault : std::int8_t { none, door = -3, element = 9 };
struct Inside {
    [[=openidl::summary("degrees Celsius; \"inside\", not [[outside]]")]] double celsius = 0;
    openidl::Instant when{};
};
struct Program {
    [[=openidl::summary("degrees Celsius")]] double celsius = 0;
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
struct [[=openidl::interface("example.org/pin", 1)]] Pin {
    [[=openidl::summary("high or low, where it goes out"), =openidl::reversible]]
    typename Side::template State<bool> high;
    [[=openidl::summary("it has changed")]] typename Side::template Samples<bool> changed;
};
template <class Side>
struct [[=openidl::interface("example.org/kiln", 1)]] Kiln {
    [[=openidl::summary("the temperature inside, once a second")]]
    typename Side::template Samples<Inside> inside;
    [[=openidl::summary("heats to so much and holds it so long"), =openidl::external,
      =openidl::carried_out]]
    typename Side::template State<Program> program;
    [[=openidl::summary("what it does now")]]
    Side::template State<Runs> runs;
    [[=openidl::summary("its memory of firings: who fired, and when"), =openidl::named]]
    typename Side::template Exchange<Transfer, void> reads;
    [[=openidl::summary("replaces its program"), =openidl::irreversible]]
    typename Side::template Exchange<Transfer, std::uint32_t, 1> writes;
    [[=openidl::summary("a contact on its back, by its number")]]
    typename Side::template Gives<std::uint32_t, Pin, 2> contacts;
    [[=openidl::summary("its console"), =openidl::reversible]]
    Side::Bytes console;
    int not_a_member = 0;
};
}
