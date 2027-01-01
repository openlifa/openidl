// refused at 6: has a base class
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Thing {}; template <class Side> struct [[=openidl::named("bad", 1)]] Lamp : Thing { [[=openidl::says("on")]] Side::template State<bool> on; };
}
