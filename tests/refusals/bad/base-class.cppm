// refused at 6: interface acme::I has a base class
export module bad;
import std;
export namespace acme {
struct B {};
struct I : B { virtual ~I() = default; virtual void f() = 0; };
}
