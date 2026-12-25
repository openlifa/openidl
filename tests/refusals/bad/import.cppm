// refused at 4: a description imports std alone
export module bad;
import std;
import other.module;
export namespace acme {
struct I { virtual ~I() = default; virtual void f() = 0; };
}
