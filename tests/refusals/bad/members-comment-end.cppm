// refused at 6: a note has no
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("on */ off")]] Side::template State<bool> on; };
}
