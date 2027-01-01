// refused at 6: has no sentence
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { Side::template State<bool> on; };
}
