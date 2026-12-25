// refused at 5: struct acme::V is not an aggregate
export module bad;
import std;
export namespace acme {
struct V { V() = default; V(int) {} int a = 0; };
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
