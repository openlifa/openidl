// refused at 6: is a template's specialisation
export module bad;
import std;
export namespace acme {
template <class T> struct T_ { virtual ~T_() = default; virtual void t(T) {} };
struct I { virtual ~I() = default; virtual void f(T_<int>& t) = 0; };
}
