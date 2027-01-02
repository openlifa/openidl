// refused at 6: from 1 to 65535 at once
export module bad;
import std;
import openidl.members;
export namespace bad {
struct Ask { int n = 0; }; template <class Side> struct [[=openidl::interface("bad", 1)]] Lamp { [[=openidl::summary("asks")]] Side::template Exchange<Ask, void, 0> asks; };
}
