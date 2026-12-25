// The interface of openidl's clause 3.2, implemented and used in one program:
// called directly, then through two sides and `openidl_side', as a plugin and its
// host are.
import std;
import openidl;
import acme.filter;

namespace {

int failures = 0;

void check(bool held, std::string_view what) {
    std::println("{} {}", held ? "ok  " : "FAIL", what);
    failures += held ? 0 : 1;
}

struct TooStrong : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Blur final : acme::Filter {
    std::string name() const override { return "blur"; }
    acme::Image apply(const acme::Image& in, double strength, acme::Log& log) override {
        if (strength < 0) throw std::invalid_argument("a strength is not negative");
        if (strength > 10) throw TooStrong("more than the filter has");
        log.line(std::format("{}x{}", in.width, in.height));  // a call back
        acme::Image out = in;
        for (auto& pixel : out.pixels) pixel = static_cast<std::uint8_t>(pixel / (1 + strength));
        return out;
    }
};

struct Lines final : acme::Log {
    std::vector<std::string> seen;
    void line(const std::string& text) override { seen.push_back(text); }
};

// What a user does with a filter, wherever the filter is.
void use(acme::Filter& filter, std::string_view how) {
    Lines log;  // lent for the call: the filter calls it back
    const acme::Image in{ 2, 1, { 200, 100 } };
    const acme::Image out = filter.apply(in, 1.0, log);
    check(filter.name() == "blur", std::format("{}: the name", how));
    check(out.width == 2 && out.pixels == std::vector<std::uint8_t>{ 100, 50 }, std::format("{}: the result", how));
    check(log.seen == std::vector<std::string>{ "2x1" }, std::format("{}: the borrowed object was called", how));
    try {
        filter.apply(in, -1.0, log);
        check(false, "a failure");
    } catch (const std::invalid_argument& error) {
        check(std::string_view(error.what()) == "a strength is not negative", std::format("{}: a standard exception is that exception", how));
    }
}

}  // namespace

int main() {
    Blur blur;
    use(blur, "direct");

    // The plugin's side serves new filters; the host's side calls it.
    const auto plugin = openidl::Side::create();
    const auto host = openidl::Side::create();
    plugin->serve<acme::Filter>([] { return std::make_shared<Blur>(); });
    plugin->peer(host->offered());
    host->peer(plugin->offered());
    {
        const std::shared_ptr<acme::Filter> filter = host->make<acme::Filter>();
        use(*filter, "through a side");

        Lines log;
        try {
            filter->apply({}, 11, log);
            check(false, "a failure of another type");
        } catch (const openidl::Failed& error) {
            check(error.type().ends_with("TooStrong") && std::string_view(error.what()) == "more than the filter has",
                  "through a side: another exception is Failed, with its type's name");
        }

        host->end();
        try {
            filter->name();
            check(false, "an ended side");
        } catch (const openidl::Ended&) {
            check(true, "through a side: a side that has ended answers Ended");
        }
    }

    check(std::string_view(openidl::Interface<acme::Filter>::description) ==
              "interface acme::Filter\n"
              "  1 std::string name() const\n"
              "  2 acme::Image apply(const acme::Image&, double, acme::Log&)\n"
              "interface acme::Log\n"
              "  1 void line(const std::string&)\n"
              "value acme::Image\n"
              "  std::int32_t width\n"
              "  std::int32_t height\n"
              "  std::vector<std::uint8_t> pixels\n",
          "the description is the text of clause 4");
    return failures == 0 ? 0 : 1;
}
