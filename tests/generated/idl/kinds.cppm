// Every kind of value of SPEC 3.3, and the forms of a function of 3.2.
module;
export module kinds;
import std;
import openidl;

export namespace kinds {
using Count = std::size_t;

enum class Colour : std::uint8_t { red, green, blue };
enum class Level : std::int32_t { low = -1, high = 1000000 };

struct Point { double x = 1.5; double y = 0; };
struct Numbers {
    bool flag = true;
    char letter = 'k';
    signed char tiny = -1;
    unsigned char byte = 255;
    short small = -2;
    unsigned medium = 3;
    long long large = -4;
    Count count = 5;
    float ratio = 0.5f;
    double exact = 0.25;
};
struct Tree {
    std::string name;
    std::vector<Tree> branches;
};
struct Everything {
    Numbers numbers;
    Colour colour = Colour::blue;
    Level level = Level::high;
    std::vector<bool> bits;
    std::optional<Point> at;
    std::array<std::int32_t, 3> three{};
    std::map<std::string, Point> named;
    Tree tree;
};

struct Sink {
    virtual ~Sink() = default;
    virtual void put(std::int32_t value) = 0;
    virtual std::int32_t total() const = 0;
};

struct Probe {
    virtual ~Probe() = default;
    virtual Everything echo(const Everything& given) = 0;
    virtual std::int32_t add(std::int32_t, std::int32_t second = 2) const = 0;
    virtual std::string add(const std::string& first, const std::string& second) const = 0;
    virtual void feed(Sink& sink, std::vector<std::int32_t> values) = 0;
    virtual std::int32_t read(const Sink& sink) = 0;
    virtual openidl::Buffer twice(openidl::Buffer memory) = 0;
    virtual void fail(std::int32_t which) = 0;
    virtual std::map<std::string, std::vector<std::optional<Colour>>> nested() const { return {}; }
};
}
