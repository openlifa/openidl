// refused at 6: a pointer, reference, array, union or function is not a value
export module bad;
import std;
export namespace acme {
union V { int a; float b; };
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
