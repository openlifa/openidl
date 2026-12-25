// refused at 5: acme::I::f is virtual and not public
export module bad;
import std;
export namespace acme {
class I { virtual void f() = 0; public: virtual ~I() = default; };
}
