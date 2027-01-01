// refused at 6: a pointer, reference, array, union or function is not a value
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("its name")]] Side::template Samples<const char*> name; };
}
