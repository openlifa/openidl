// refused at 6: its effect is not external
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("on"), =openidl::carried_out]] Side::template State<bool> on; };
}
