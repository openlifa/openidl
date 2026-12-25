// refused at 5: struct acme::V has no field
export module bad;
import std;
export namespace acme {
struct V {};
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
