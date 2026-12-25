// refused at 5: an operator or a conversion is not a function
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void operator()() = 0; };
}
