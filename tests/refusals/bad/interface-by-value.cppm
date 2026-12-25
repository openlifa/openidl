// refused at 6: takes an interface by value
export module bad;
import std;
export namespace acme {
struct L { virtual ~L() = default; virtual void l() {} };
struct I { virtual ~I() = default; virtual void f(L log) = 0; };
}
