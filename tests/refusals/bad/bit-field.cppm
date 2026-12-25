// refused at 5: a field is a public member with a name and no bit-field
export module bad;
import std;
export namespace acme {
struct V { int a : 3; };
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
