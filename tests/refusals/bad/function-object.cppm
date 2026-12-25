// refused at 5: not a value
export module bad;
import std;
export namespace acme {
struct I { virtual ~I() = default; virtual void f(const std::function<void()>& then) = 0; };
}
