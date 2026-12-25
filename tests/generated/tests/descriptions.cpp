// Clause 4: the description of each interface is, byte for byte, that of
// conformance/descriptions/, whatever system the declarations were read on.
import std;
import openidl;
import acme.v1;
import kinds;

int main() {
    int failures = 0;
    const auto held = [&](const char* file, std::string_view description) {
        // `mcpp test' runs a test where it was started: this package.
        std::ifstream in(std::string("../../conformance/descriptions/") + file, std::ios::binary);
        std::string wanted(std::istreambuf_iterator<char>(in), {});
        std::erase(wanted, '\r');
        if (wanted != description) {
            std::println("FAIL {}:\n{}", file, description);
            ++failures;
        }
    };
    held("shape.txt", openidl::Interface<acme::Shape>::description);
    held("probe.txt", openidl::Interface<kinds::Probe>::description);
    held("sink.txt", openidl::Interface<kinds::Sink>::description);
    std::println("descriptions: {}", failures == 0 ? "ok" : "failed");
    return failures == 0 ? 0 : 1;
}
