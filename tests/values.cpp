// Clause 5: the bytes of each value of conformance/values.txt, read back, and
// refused when they are cut short or have a byte too many.
import std;
import openidl;

namespace acme {
enum class Colour : std::uint8_t { red = 0, blue = 2 };
struct Image { int width = 0; int height = 0; std::vector<std::uint8_t> pixels; };
}

template <> struct openidl::Value<acme::Image> {
    static constexpr std::string_view name = "acme::Image";
    static constexpr auto fields = std::tuple{ &acme::Image::width, &acme::Image::height, &acme::Image::pixels };
    static constexpr std::array<std::string_view, 3> names{ "width", "height", "pixels" };
};

namespace {

int failures = 0;

void check(bool held, std::string_view what) {
    if (!held) std::println("FAIL {}", what);
    failures += held ? 0 : 1;
}

std::string hex(std::string_view bytes) {
    std::string out;
    for (const char c : bytes) out += std::format("{:02x}", static_cast<unsigned char>(c));
    return out;
}

template <class T> bool equal(const T& a, const T& b) {
    if constexpr (std::same_as<T, acme::Image>) return a.width == b.width && a.height == b.height && a.pixels == b.pixels;
    else return a == b;
}

// Whether the bytes are read whole, as a message is.
template <class T> bool reads(std::string_view bytes) {
    try {
        openidl::Reader in{ bytes };
        in.get<T>();
        in.finish();
        return true;
    } catch (const openidl::Malformed&) {
        return false;
    }
}

std::map<std::string, std::string> stated;
std::set<std::string> held;

template <class T> void value(const std::string& name, const T& given) {
    held.insert(name);
    openidl::Writer out;
    out.put(given);
    const std::string bytes = out.bytes();
    check(hex(bytes) == stated[name], name + ": its bytes, " + hex(bytes));
    openidl::Reader in{ bytes };
    check(equal(in.get<T>(), given), name + ": read back");
    in.finish();
    for (std::size_t cut = 0; cut < bytes.size(); ++cut)
        check(!reads<T>(std::string_view(bytes).substr(0, cut)), std::format("{}: cut to {} bytes is refused", name, cut));
    check(!reads<T>(bytes + '\0'), name + ": a byte too many is refused");
}

std::string trimmed(std::string_view text) {
    while (!text.empty() && text.front() == ' ') text.remove_prefix(1);
    while (!text.empty() && (text.back() == ' ' || text.back() == '\r')) text.remove_suffix(1);
    return std::string(text);
}

}  // namespace

int main() {
    std::ifstream file("conformance/values.txt");
    for (std::string line; std::getline(file, line);) {
        const auto last = line.rfind('|');
        if (last != std::string::npos) stated[trimmed(line.substr(0, line.find('|')))] = trimmed(line.substr(last + 1));
    }
    check(!stated.empty(), "conformance/values.txt is read");

    value("true", true);
    value("minus", std::int8_t{ -1 });
    value("word", std::uint16_t{ 513 });
    value("negative", std::int32_t{ -2 });
    value("wide", std::uint64_t{ 0x0102030405060708 });
    value("single", 1.5f);
    value("double", -2.0);
    value("char", 'A');
    value("text", std::string("h\xc3\xa9llo"));
    value("words", std::vector<std::uint16_t>{ 1, 2 });
    value("three", std::array<std::uint8_t, 3>{ 7, 8, 9 });
    value("none", std::optional<std::int32_t>{});
    value("some", std::optional<std::int32_t>{ 5 });
    value("ordered", std::map<std::string, std::int8_t>{ { "b", 2 }, { "a", 1 } });
    value("colour", acme::Colour::blue);
    value("image", acme::Image{ 2, 1, { 200, 100 } });
    value("nested", std::vector<std::vector<std::string>>{ { "a" }, {} });
    check(held.size() == stated.size(), "every value of the file has its case");

    // A length the message cannot hold is refused before memory is taken for it.
    check(!reads<std::vector<std::uint64_t>>(std::string_view("\xff\xff\xff\xff", 4)), "a vector of four milliards of elements");
    check(!reads<std::string>(std::string_view("\xff\xff\xff\x7f" "a", 5)), "a string longer than the message");
    check(!reads<bool>(std::string_view("\x02", 1)), "a bool is 0 or 1");
    check(!reads<std::map<std::int8_t, bool>>(std::string_view("\x02\0\0\0\x01\x01\x01\x01", 8)), "a key stated twice");

    std::println("{}", failures == 0 ? "values: ok" : "values: failed");
    return failures == 0 ? 0 : 1;
}
