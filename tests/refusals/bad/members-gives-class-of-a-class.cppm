// refused at 6: an interface is a class of a namespace
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Board { template <class Side> struct [[=openidl::interface("pin", 1)]] Pin { [[=openidl::summary("high")]] Side::template State<bool> high; }; }; template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("a pin")]] Side::template Gives<int, Board::Pin> pins; };
}
