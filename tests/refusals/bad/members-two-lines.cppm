// refused at 6: its sentence is one line
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("on\nand off")]] Side::template State<bool> on; };
}
