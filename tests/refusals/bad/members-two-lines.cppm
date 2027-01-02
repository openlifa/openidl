// refused at 6: its summary is one line
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("on\nand off")]] Side::template State<bool> on; };
}
