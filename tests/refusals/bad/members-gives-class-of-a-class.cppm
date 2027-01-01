// refused at 6: an interface is a class of a namespace
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Board { template <class Side> struct [[=openidl::named("pin", 1)]] Pin { [[=openidl::says("high")]] Side::template State<bool> high; }; }; template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("a pin")]] Side::template Gives<int, Board::Pin> pins; };
}
