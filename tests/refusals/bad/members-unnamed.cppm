// refused at 2: no interface
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct Lamp { [[=openidl::summary("on")]] Side::template State<bool> on; };
}
