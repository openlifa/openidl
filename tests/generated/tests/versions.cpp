// Clause 7, in the two directions: a newer host with an older plugin, and an
// older host with a newer one. `acme.v2' adds a field and two functions.
import std;
import openidl;
import acme.v1;
import acme.v2;

namespace {

int failures = 0;
void check(bool held, std::string_view what) {
    if (!held) {
        std::println("FAIL {}", what);
        ++failures;
    }
}

std::string as_v1(std::string_view description) {
    std::string text(description);
    for (std::size_t at = 0; (at = text.find("acme2::", at)) != std::string::npos;) text.replace(at, 7, "acme::");
    return text;
}

template <class Log> struct Lines final : Log {
    std::vector<std::string> seen;
    void line(const std::string& text) override { seen.push_back(text); }
};

struct Old final : acme::Shape {
    acme::Size size() const override { return { 3 }; }
    std::string describe(const acme::Size& at, acme::Log& log) override {
        log.line("old");
        return std::to_string(at.width);
    }
};

struct New final : acme2::Shape {
    acme2::Size size() const override { return { 5, 9 }; }
    std::string describe(const acme2::Size& at, acme2::Log& log) override {
        log.warn("new");
        return std::format("{}x{}", at.width, at.height);
    }
    int sides() const override { return 3; }
};

// A host of `Host' and a plugin of `Plugin': the host compares and tells the other.
template <class Host, class Plugin, class Made> std::shared_ptr<Host> open(std::shared_ptr<openidl::Side>& host,
                                                                          std::shared_ptr<openidl::Side>& plugin) {
    host = openidl::Side::create();
    plugin = openidl::Side::create();
    plugin->template serve<Plugin>([] { return std::make_shared<Made>(); });
    plugin->peer(host->offered());
    host->peer(plugin->offered());
    const auto agreed = openidl::compare(as_v1(openidl::Interface<Host>::description),
                                         as_v1(openidl::Interface<Plugin>::description));
    if (!agreed) {
        check(false, std::format("the two agree: {} / {}", agreed.error().mine, agreed.error().theirs));
        return nullptr;
    }
    host->agree(agreed->mine, openidl::Interface<Host>::blocks);
    plugin->agree(agreed->theirs, openidl::Interface<Plugin>::blocks);
    return host->template make<Host>();
}

}  // namespace

int main() {
    std::shared_ptr<openidl::Side> host, plugin;
    {
        const auto shape = open<acme2::Shape, acme::Shape, Old>(host, plugin);
        if (!shape) return 1;
        const acme2::Size size = shape->size();
        check(size.width == 3 && size.height == 7, "a newer host: the field the plugin lacks has its default");
        check(shape->sides() == 4, "a newer host: the function the plugin lacks is answered by its default");
        Lines<acme2::Log> log;
        check(shape->describe({ 11, 12 }, log) == "11", "a newer host: the plugin reads the fields it has");
        check(log.seen == std::vector<std::string>{ "old" }, "a newer host: the call back");
    }
    {
        const auto shape = open<acme::Shape, acme2::Shape, New>(host, plugin);
        if (!shape) return 1;
        check(shape->size().width == 5, "an older host: the fields it has");
        Lines<acme::Log> log;
        check(shape->describe({ 11 }, log) == "11x7", "an older host: the plugin reads its default");
        check(log.seen == std::vector<std::string>{ "warning: new" },
              "an older host: the function it lacks is answered by its default on the caller's side");
    }
    std::println("versions: {}", failures == 0 ? "ok" : "failed");
    return failures == 0 ? 0 : 1;
}
