// refused at 6: not an interface as members of this description
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct Pin {}; template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("a pin")]] Side::template Gives<int, Pin> pins; };
}
