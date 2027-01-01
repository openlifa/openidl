// refused at 1: a comment that reads
export module bad;
import std;
import openidl.members;
export namespace bad {
/*[[=this is no note]]*/ template <class Side> struct [[=openidl::named("bad", 1)]] Lamp { [[=openidl::says("on")]] Side::template State<bool> on; };
}
