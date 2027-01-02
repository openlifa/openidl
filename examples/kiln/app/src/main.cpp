// The interface of openidl's clause 3.4: one program uses a kiln in this process, and the same one at the other end of a line.
import std;
import openidl.members;
import acme.kiln;

using namespace openidl;
using Kiln = acme::Kiln<Here>;

// Whoever makes a kiln: it holds the members, and does what is wanted.
struct Maker {
    Kiln kiln;
    double celsius = 20;
    Instant now{};

    Maker() { kiln.program.is({}), kiln.stage.is(acme::Stage::off); }
    void second() {
        if (const auto wanted = kiln.program.wanted()) {
            if (wanted->celsius > 1300) kiln.program.refuse(Error::bad_value);
            else kiln.program.is(*wanted), kiln.stage.is(acme::Stage::heating);
        }
        const double to = kiln.program.now()->celsius;
        if (celsius < to) celsius = std::min(celsius + 100, to);
        else if (kiln.stage.now() == acme::Stage::heating) kiln.stage.is(acme::Stage::holding);
        kiln.inside.put({ celsius, now += std::chrono::seconds(1) });
    }
};

// Whoever uses one, wherever it is. `second' lets one go by.
bool fires(Kiln& kiln, const std::function<void()>& second) {
    (void)kiln.program.set({ 2000, 10 }), second();
    std::optional<Error> refused;
    while (const auto told = kiln.program.next()) refused = told->refused;
    (void)kiln.program.set({ 600, 10 });
    double hottest = 0;
    for (int i = 0; i < 20 && kiln.stage.now() != acme::Stage::holding; ++i) {
        second();
        while (const auto inside = kiln.inside.next()) hottest = inside->celsius;
    }
    std::println("  2000 degrees refused: {}; holds {} degrees at {}", refused == Error::bad_value, hottest, kiln.program.now()->celsius);
    return refused == Error::bad_value && hottest == 600 && kiln.stage.now() == acme::Stage::holding;
}

// What carries messages to the other side: here a list; a pipe, a connection or a serial line has the same two functions.
struct Line {
    static constexpr bool shares = false;
    std::deque<std::vector<std::byte>> waits;
    bool say(std::span<const std::byte> message) { return waits.emplace_back(message.begin(), message.end()), true; }
    std::span<std::byte> memory(std::uint32_t) { return {}; }
};

int main() {
    std::println("{}", Members<Kiln>::description);
    for (const auto& member : Members<Kiln>::list) std::println("{}: {}", member.name, member.summary);

    std::println("here:");
    Maker maker;
    bool good = fires(maker.kiln, [&] { maker.second(); });

    std::println("from elsewhere:");
    Maker other;
    Line to_provider, to_user;
    Served<Kiln, Line> served(other.kiln, to_user);
    Remote<Kiln, Line> remote(to_provider);
    good &= fires(remote.object, [&] {
        remote.step();
        for (; !to_provider.waits.empty(); to_provider.waits.pop_front()) good &= served.hear(to_provider.waits.front());
        other.second();
        served.step();
        for (; !to_user.waits.empty(); to_user.waits.pop_front()) good &= remote.hear(to_user.waits.front());
    });
    return good ? 0 : 1;
}
