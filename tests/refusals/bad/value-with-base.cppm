// refused at 6: struct acme::V has a base class
export module bad;
import std;
export namespace acme {
struct B { int b; };
struct V : B { int a; };
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
