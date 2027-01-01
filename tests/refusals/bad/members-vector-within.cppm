// refused at 6: it has no greatest size
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Names { std::vector<int> all; }; template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("its names")]] Side::template State<Names> names; };
}
