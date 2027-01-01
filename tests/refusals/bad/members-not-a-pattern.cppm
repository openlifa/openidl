// refused at 6: not a pattern
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("on")]] bool on; };
}
