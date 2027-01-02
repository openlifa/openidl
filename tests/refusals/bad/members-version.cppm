// refused at 6: its version from 1
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 0)]] Lamp { [[=openidl::summary("on")]] Side::template State<bool> on; };
}
