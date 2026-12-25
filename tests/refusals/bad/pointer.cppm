// refused at 5: a pointer, reference, array, union or function is not a value
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f(const char* text) = 0; };
}
