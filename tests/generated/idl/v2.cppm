// acme.v1 as a later version of it: a field and two functions added at the end.
// Its namespace differs so that one program holds both; the tests compare the
// descriptions with `acme2' read as `acme'.
export module acme.v2;
import std;
export namespace acme2 {
struct Size { int width = 0; int height = 7; };
struct Log {
    virtual ~Log() = default;
    virtual void line(const std::string& text) = 0;
    virtual void warn(const std::string& text) { line("warning: " + text); }
};
struct Shape {
    virtual ~Shape() = default;
    virtual Size size() const = 0;
    virtual std::string describe(const Size& at, Log& log) = 0;
    virtual int sides() const { return 4; }
};
}
