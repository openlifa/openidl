// refused at 6: it has no greatest size
export module bad;
import std;
import openidl.members;
export namespace bad {
template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("its name")]] Side::template State<std::string> name; };
}
