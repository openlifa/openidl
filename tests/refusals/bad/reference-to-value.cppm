// refused at 5: taken by a reference that is not to const
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f(std::string& out) = 0; };
}
