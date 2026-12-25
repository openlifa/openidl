// refused at 5: a value is not const or volatile
export module bad;
import std;
export namespace acme {
struct V { const int a = 1; };
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
