// refused at 5: not an enumeration of this description
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f(const std::vector<std::byte>& bytes) = 0; };
}
