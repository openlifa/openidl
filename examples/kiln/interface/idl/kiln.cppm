export module acme.kiln;
import std;
import openidl.members;
export namespace acme {
enum class Stage { off, heating, holding, cooling };
struct Inside {
    [[=openidl::summary("degrees Celsius")]] double celsius = 0;
    openidl::Instant when{};
};
struct Program {
    [[=openidl::summary("degrees Celsius, at most 1300")]] double celsius = 0;
    [[=openidl::summary("how long it holds them")]] double minutes = 0;
};
template <class Side>
struct [[=openidl::interface("example.org/kiln", 1)]] Kiln {
    [[=openidl::summary("the temperature inside, once a second")]]
    Side::template Samples<Inside> inside;
    [[=openidl::summary("heats to so much and holds it so long"), =openidl::external, =openidl::carried_out]]
    Side::template State<Program> program;
    [[=openidl::summary("what it does now")]]
    Side::template State<Stage> stage;
};
}
