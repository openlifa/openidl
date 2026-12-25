export module acme.v1;
import std;
export namespace acme {
struct Size { int width = 0; };
struct Log {
    virtual ~Log() = default;
    virtual void line(const std::string& text) = 0;
};
struct Shape {
    virtual ~Shape() = default;
    virtual Size size() const = 0;
    virtual std::string describe(const Size& at, Log& log) = 0;
};
}
