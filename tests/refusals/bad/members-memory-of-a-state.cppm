// refused at 6: names memory
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("where it is")]] Side::template State<openidl::Data> at; };
}
