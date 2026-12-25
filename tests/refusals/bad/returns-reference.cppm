// refused at 5: acme::I::f returns a reference
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual const std::string& f() const = 0; };
}
