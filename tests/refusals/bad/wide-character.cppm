// refused at 5: a wide or Unicode character type is not a value
export module bad;
import std;
export namespace acme {
struct V { wchar_t c; };
struct I { virtual ~I() = default; virtual void f(V v) = 0; };
}
