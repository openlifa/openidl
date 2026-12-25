// refused at 5: interface acme::I is final
export module bad;
import std;
export namespace acme {
struct I final { virtual ~I() = default; virtual void f() {} };
}
