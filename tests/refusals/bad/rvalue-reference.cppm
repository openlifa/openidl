// refused at 5: is taken by &&
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f(std::string&& in) = 0; };
}
