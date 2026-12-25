export module acme.filter;
import std;
export namespace acme {
struct Image  { int width = 0; int height = 0; std::vector<std::uint8_t> pixels; };
struct Log    { virtual ~Log() = default;    virtual void line(const std::string& text) = 0; };
struct Filter { virtual ~Filter() = default; virtual std::string name() const = 0;
                virtual Image apply(const Image& in, double strength, Log& log) = 0; };
}
