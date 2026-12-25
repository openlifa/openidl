// refused at 5: interface acme::I has a data member
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; int n; virtual void f() = 0; };
}
