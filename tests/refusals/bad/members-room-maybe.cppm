// refused at 6: at most one openidl::Data and one openidl::Room
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Reads { std::optional<openidl::Room> one; }; template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("reads")]] Side::template Exchange<Reads, void> reads; };
}
