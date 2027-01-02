// refused at 6: a pointer, reference, array, union or function is not a value
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("its name")]] Side::template Samples<const char*> name; };
}
