// refused at 1: a description is a module interface unit
namespace acme {
struct I { virtual ~I() = default; virtual void f() = 0; };
}
