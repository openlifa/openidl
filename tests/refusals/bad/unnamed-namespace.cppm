// refused at 6: an interface is a class of a named namespace
export module bad;
import std;
export namespace acme {
namespace {
struct I { virtual ~I() = default; virtual void f() = 0; };
}
}
