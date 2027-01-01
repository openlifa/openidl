// refused at 6: its version from 1
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("bad", 0)]] Lamp { [[=openidl::says("on")]] Side::template State<bool> on; };
}
