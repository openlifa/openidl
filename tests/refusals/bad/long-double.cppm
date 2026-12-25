// refused at 5: float and double are values
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f(long double v) = 0; };
}
