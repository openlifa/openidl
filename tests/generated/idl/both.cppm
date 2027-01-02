// The same values in both forms: a class with virtual functions, and members.
export module both;
import std;
export namespace both {
enum class Colour : std::uint8_t { red, green = 4 };
struct Point { double x = 0; std::int16_t y = 0; };
struct Mark { Point at; Colour colour{}; std::optional<Point> to; std::array<bool, 3> seen{}; std::uint64_t count = 0; char letter = 0; float weight = 0; };
struct Shown {
    virtual ~Shown() = default;
    virtual Mark mark(const Mark& given) = 0;
};
template <class Side> struct [[=openidl::interface("both.marks", 2)]] Marks {
    [[=openidl::summary("a mark")]] typename Side::template State<Mark> mark;
};
}
