// Clause 7, an earlier form of an interface: its description states the current
// names, the generated adapter forwards what both forms take alike, leaves pure
// what the earlier form has in another shape, and a default answers for what it
// does not have.
import std;
import openidl;
import acme.now;
import acme.then;

namespace {

int failures = 0;
void check(bool held, std::string_view what) {
    if (!held) {
        std::println("FAIL {}", what);
        ++failures;
    }
}

struct Lines final : now::Log {
    std::vector<std::string> seen;
    void line(const std::string& text) override { seen.push_back(text); }
};

struct Old final : then::Shape {
    then::Size size() const override { return { 3, { "a", "b" }, then::Kind::square }; }
    std::string describe(const then::Size& at, then::Log& log) override {
        log.line("from the earlier form");
        return std::format("{} {} {}", at.width, at.tags.size(), at.kind ? static_cast<int>(*at.kind) : -1);
    }
    std::int32_t scaled(std::int32_t by) const override { return 3 * by; }
};

using Adapter = openidl::Interface<now::Shape>::From<then::Shape>;
// `scaled' and `renumbered' are of another shape there: an adapter's author writes them.
static_assert(std::is_abstract_v<Adapter>);

struct From final : Adapter {
    using Adapter::Adapter;
    std::int64_t scaled(std::int64_t by) const override { return openidl_to->scaled(static_cast<std::int32_t>(by)); }
    int renumbered() const override { return static_cast<int>(openidl_to->renumbered()); }
};

}  // namespace

int main() {
    const std::string_view earlier = openidl::Interface<then::Shape>::description;
    check(earlier.find("then::") == std::string_view::npos && earlier.starts_with("interface now::Shape\n"),
          "the earlier form is described under the current names");
    check(!openidl::compare(openidl::Interface<now::Shape>::description, earlier),
          "the two forms are different interfaces");

    From shape{ std::make_shared<Old>() };
    now::Shape& current = shape;
    const now::Size size = current.size();
    check(size.width == 3 && size.tags.size() == 2 && size.kind == now::Kind::square, "a result of the earlier form");
    Lines log;
    check(current.describe({ 11, { "x" }, now::Kind::square }, log) == "11 1 1", "arguments of the current form");
    check(log.seen == std::vector<std::string>{ "from the earlier form" }, "a borrowed object of the current form");
    check(current.scaled(5) == 15 && current.renumbered() == 2, "what the author wrote");
    check(current.sides() == 3, "a function both take alike is the earlier one's");
    check(current.added() == 9, "a function the earlier form lacks is answered by its default");
    return failures == 0 ? 0 : 1;
}
