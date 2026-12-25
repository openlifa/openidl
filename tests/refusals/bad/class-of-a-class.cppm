// refused at 5: is a class of a class
export module bad;
import std;
export namespace acme {
struct O { struct I { virtual ~I() = default; virtual void f() = 0; }; virtual ~O() = default; virtual void g(I&) = 0; };
}
