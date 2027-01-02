// refused at 6: has a base class
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Thing {}; template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp : Thing { [[=openidl::summary("on")]] Side::template State<bool> on; };
}
