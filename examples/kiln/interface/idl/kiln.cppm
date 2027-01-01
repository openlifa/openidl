export module acme.kiln;
import std;
import openidl.members;
export namespace acme {
enum class Stage { off, heating, holding, cooling };
struct Inside {
    [[=openidl::says("degrees Celsius")]] double celsius = 0;
    openidl::Instant when{};
};
struct Program {
    [[=openidl::says("degrees Celsius, at most 1300")]] double celsius = 0;
    [[=openidl::says("how long it holds them")]] double minutes = 0;
};
template <class Side>
struct [[=openidl::named("example.org/kiln", 1)]] Kiln {
    [[=openidl::says("the temperature inside, once a second")]]
    Side::template Samples<Inside> inside;
    [[=openidl::says("heats to so much and holds it so long", openidl::Effect::external), =openidl::carried_out]]
    Side::template State<Program> program;
    [[=openidl::says("what it does now")]]
    Side::template State<Stage> stage;
};
}
