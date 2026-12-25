// The current form of an interface whose earlier form is `acme.then': `scaled' takes and answers other integers, and
// `added' is new.
export module acme.now;
import std;
export namespace now {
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
    virtual std::int64_t scaled(std::int64_t by) const = 0;
    virtual int sides() const { return 4; }
    virtual int added() const { return 9; }
    virtual int renumbered() const { return 1; }
};
}
