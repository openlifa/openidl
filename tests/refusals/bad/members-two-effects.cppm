// refused at 6: has two effects
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("on"), =openidl::external, =openidl::reversible]] Side::template State<bool> on; };
}
