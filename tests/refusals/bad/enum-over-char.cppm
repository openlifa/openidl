// refused at 5: its integer is stated by width
export module bad;
import std;
export namespace acme {
enum class E : char { a };
struct I { virtual ~I() = default; virtual void f(E e) = 0; };
}
