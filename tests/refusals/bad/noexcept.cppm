// refused at 5: acme::I::f is noexcept
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f() noexcept = 0; };
}
