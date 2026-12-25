// The earlier form of `acme.now', declared beside it in a namespace of its own and stated under its names.
export module acme.then;
import std;
export namespace then {
enum class Kind : std::uint8_t { round, square };
struct Size { int width = 0; std::vector<std::string> tags; std::optional<Kind> kind; };
struct Log {
    virtual ~Log() = default;
    virtual void line(const std::string& text) = 0;
};
struct Shape {
    virtual ~Shape() = default;
    virtual Size size() const = 0;
    virtual std::string describe(const Size& at, Log& log) = 0;
    virtual std::int32_t scaled(std::int32_t by) const = 0;
    virtual int sides() const { return 3; }
    virtual std::int64_t renumbered() const { return 2; }
};
}
