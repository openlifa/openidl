// refused at 5: a description has no conditional part
export module bad;
import std;
export namespace acme {
#ifdef _WIN32
struct V { int a; };
#endif
}
