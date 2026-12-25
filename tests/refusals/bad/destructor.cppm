// refused at 5: interface acme::I has a destructor that is not virtual
export module bad;
import std;
export namespace acme {
struct I { virtual void f() = 0; };
}
