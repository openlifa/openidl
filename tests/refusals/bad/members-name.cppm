// refused at 6: its name is of small letters
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("Bad Lamp", 1)]] Lamp { [[=openidl::says("on")]] Side::template State<bool> on; };
}
