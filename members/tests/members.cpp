// What the patterns hold, here and from elsewhere: one program is run against a provider in the same program, and against one at
// the other end of a line that has little room.
import std;
import openidl.members;

using namespace openidl;
using namespace std::chrono_literals;

namespace acme {
enum class Stage { off, heating, cooling };
struct Inside { double celsius = 0; Instant when{}; };
struct Program { double celsius = 0, minutes = 0; };
struct Runs { Stage stage{}; Bounded<char, 8> says; };
struct Transfer { Data write; Room read; };
struct Level { bool high = false; };

template <class Side> struct Pin {
    typename Side::template State<Level> level;
    typename Side::template Samples<Level> changed;
    typename Side::template Exchange<Transfer, void, 2> transfers;
};
template <class Side> struct Kiln {
    typename Side::template Samples<Inside> inside;
    typename Side::template State<Program> program;
    typename Side::template State<Runs> runs;
    typename Side::template Exchange<Transfer, std::uint32_t> transfers;
    typename Side::template Gives<std::uint32_t, Pin, 3> pins;
    typename Side::Bytes line;
};
}  // namespace acme

// As the generator writes them.
template <> struct openidl::Enumeration<acme::Stage> {
    static constexpr std::string_view name = "acme::Stage";
    static constexpr std::array<acme::Stage, 3> values{ acme::Stage::off, acme::Stage::heating, acme::Stage::cooling };
    static constexpr std::array<std::string_view, 3> names{ "off", "heating", "cooling" };
};
template <> struct openidl::Value<acme::Inside> { static constexpr auto fields = std::tuple{ &acme::Inside::celsius, &acme::Inside::when }; };
template <> struct openidl::Value<acme::Program> { static constexpr auto fields = std::tuple{ &acme::Program::celsius, &acme::Program::minutes }; };
template <> struct openidl::Value<acme::Runs> { static constexpr auto fields = std::tuple{ &acme::Runs::stage, &acme::Runs::says }; };
template <> struct openidl::Value<acme::Transfer> { static constexpr auto fields = std::tuple{ &acme::Transfer::write, &acme::Transfer::read }; };
template <> struct openidl::Value<acme::Level> { static constexpr auto fields = std::tuple{ &acme::Level::high }; };
template <class Side> struct openidl::Members<acme::Pin<Side>> {
    static constexpr auto at = std::tuple{ &acme::Pin<Side>::level, &acme::Pin<Side>::changed, &acme::Pin<Side>::transfers };
};
template <class Side> struct openidl::Members<acme::Kiln<Side>> {
    static constexpr auto at = std::tuple{ &acme::Kiln<Side>::inside, &acme::Kiln<Side>::program, &acme::Kiln<Side>::runs,
                                           &acme::Kiln<Side>::transfers, &acme::Kiln<Side>::pins, &acme::Kiln<Side>::line };
};

namespace {

using Kiln = acme::Kiln<Here>;
using Pin = acme::Pin<Here>;

int failures = 0, held = 0;
std::string where;
void check(bool right, std::string_view what, std::source_location at = std::source_location::current()) {
    if (right) return void(++held);
    std::println("FAIL {}: {}:{}: {}", where, at.file_name(), at.line(), what);
    ++failures;
}

std::vector<std::byte> bytes(std::string_view text) {
    return { std::as_bytes(std::span(text)).begin(), std::as_bytes(std::span(text)).end() };
}
std::string text(std::span<const std::byte> from) { return { reinterpret_cast<const char*>(from.data()), from.size() }; }

// A kiln: its transfers write back what was written, twice as often; pin 9 there is not.
template <class Of = Kiln> struct Maker {
    Of* kiln;
    std::span<std::byte> memory;
    std::map<std::uint32_t, typename std::remove_reference_t<decltype(Of::pins)>::Object*> pins;
    int put_in_order = 0;
    Instant now{};

    void start() {
        kiln->program.is({ 20, 0 });
        kiln->runs.is({ acme::Stage::off, std::string_view("off") });
    }
    void transfer(auto& transfers, auto result) {
        while (const auto asked = transfers.take()) {
            const auto from = within(memory, asked->ask.write);
            const auto into = within(memory, asked->ask.read);
            if (!from || !into) { transfers.answer(asked->number, std::unexpected(Error::bad_value)); continue; }
            const std::size_t n = std::min(from->size(), into->size());
            for (std::size_t i = 0; i < n; ++i) (*into)[i] = (*from)[i];
            transfers.answer(asked->number, result(n), static_cast<std::uint32_t>(n));
        }
    }
    void step() {
        now += 1s;
        if (const auto wanted = kiln->program.wanted()) {
            if (wanted->celsius > 1200) kiln->program.refuse(Error::bad_value);
            else kiln->program.is(*wanted), kiln->runs.is({ acme::Stage::heating, std::string_view("heating and more") });
        }
        transfer(kiln->transfers, [](std::size_t n) { return Result<std::uint32_t>(static_cast<std::uint32_t>(n)); });
        while (const auto opened = kiln->pins.take()) {
            if (opened->key == 9) kiln->pins.end(opened->number, Error::no_such);
            else pins[opened->number] = opened->object, opened->object->level.is({ false });
        }
        while (const auto left = kiln->pins.leaves()) ++put_in_order, pins.erase(*left), kiln->pins.end(*left, Error::gone);
        for (auto& [number, pin] : pins) {
            if (const auto wanted = pin->level.wanted()) pin->level.is(*wanted), pin->changed.put(*wanted);
            transfer(pin->transfers, [](std::size_t) { return Result<void>(); });
        }
        // What was written comes back, a little at a time.
        const auto written = kiln->line.waiting();
        kiln->line.went(kiln->line.give(written.first(std::min<std::size_t>(written.size(), 7))));
    }
};

// One way of a line: it holds `room' messages until they are heard.
struct Way {
    std::size_t room = 2;
    std::deque<std::vector<std::byte>> said{};
    std::vector<std::vector<std::byte>>* all = nullptr;
    bool say(std::span<const std::byte> message) {
        if (said.size() == room) return false;
        said.emplace_back(message.begin(), message.end());
        if (all) all->emplace_back(message.begin(), message.end());
        return true;
    }
};

using Memory = std::array<std::byte, 256>;

// What a program does with a kiln, wherever it is. `pass' lets a while go by.
void program(Kiln& kiln, std::span<std::byte> memory, auto& maker, const std::function<void()>& pass) {
    pass();
    // ---- a state
    auto told = kiln.program.next();
    check(told && !told->refused && told->value->celsius == 20 && kiln.program.now()->celsius == 20, "who comes late is told what is");
    check(!kiln.program.next(), "and once");
    check(kiln.program.set({ 600, 90 }).has_value(), "a value is wanted");
    check(kiln.program.now()->celsius == 20, "it is not so because it is wanted");
    pass();
    told = kiln.program.next();
    check(told && !told->refused && told->value->celsius == 600 && kiln.program.now()->minutes == 90, "it is so, and that is told");
    check(kiln.runs.next() && kiln.runs.now()->stage == acme::Stage::heating && kiln.runs.now()->says.text() == "heating ", "a text is as long as it may be");
    (void)kiln.program.set({ 2000, 1 });
    pass();
    told = kiln.program.next();
    check(told && told->refused == Error::bad_value && told->value->celsius == 600, "what cannot be is refused, and what is stays");
    (void)kiln.program.set({ 100, 1 }), (void)kiln.program.set({ 200, 2 });
    pass();
    check(kiln.program.now()->celsius == 200, "the later of two holds");

    // ---- samples
    while (kiln.inside.next()) {}
    for (int i = 0; i < 3; ++i) maker.kiln->inside.put({ 20.0 + i, maker.now }), maker.now += 1s;
    pass();
    double expected = 20;
    Instant last{ -1 };
    for (int i = 0; i < 3; ++i) {
        const auto sample = kiln.inside.next();
        check(sample && sample->celsius == expected++ && sample->when > last, "samples in their order");
        if (sample) last = sample->when;
    }
    check(!kiln.inside.next() && kiln.inside.lost() == 0, "until there is none");
    for (int i = 0; i < 20; ++i) maker.kiln->inside.put({ double(i), maker.now });
    pass();
    std::uint32_t came = 0;
    while (const auto sample = kiln.inside.next()) ++came, expected = sample->celsius;
    check(expected == 19 && came < 20 && kiln.inside.lost() == 20 - came, "the oldest go, and how many is told");

    // ---- an exchange
    const auto place = [&](std::uint32_t at, std::string_view words) {
        std::ranges::copy(bytes(words), memory.begin() + at);
        return acme::Transfer{ Data{ { 1, at, std::uint32_t(words.size()) } }, Room{ { 1, at + 64, 16 } } };
    };
    check(kiln.transfers.submit(1, place(0, "one")).has_value() && kiln.transfers.submit(2, place(16, "twenty")).has_value(), "as many as it takes");
    check(kiln.transfers.submit(2, place(16, "x")).error() == Error::bad_value, "a number is of one");
    check(kiln.transfers.submit(3, acme::Transfer{ Data{ { 1, 250, 16 } }, {} }).has_value() && kiln.transfers.submit(4, place(48, "")).has_value(), "");
    check(kiln.transfers.submit(5, place(0, "")).error() == Error::not_now, "and no more");
    place(16, "twenty");
    pass();
    std::map<std::uint32_t, int> answers;
    while (const auto answered = kiln.transfers.next()) {
        ++answers[answered->number];
        if (answered->number == 1) check(answered->result == 3u && answered->filled == 3 && text(std::span(memory).subspan(64, 3)) == "one", "what was read lies where it was asked");
        if (answered->number == 2) check(answered->result == 6u && answered->filled == 6 && text(std::span(memory).subspan(80, 6)) == "twenty", "each where it was asked");
        if (answered->number == 3) check(!answered->result && answered->result.error() == Error::bad_value, "a place outside the memory is a value it does not take");
        if (answered->number == 4) check(answered->result == 0u && answered->filled == 0, "nothing is an answer too");
    }
    check(answers == std::map<std::uint32_t, int>{ { 1, 1 }, { 2, 1 }, { 3, 1 }, { 4, 1 } }, "each is answered once");

    // ---- objects
    const auto lamp = kiln.pins.open(7, 18);
    check(lamp.has_value() && (*lamp)->level.set({ true }).has_value(), "an object is there at once");
    check(kiln.pins.open(7, 19).error() == Error::bad_value && kiln.pins.open(0, 1).error() == Error::bad_value, "its number is of one, and not 0");
    check(kiln.pins.open(8, 9).has_value() && kiln.pins.open(9, 5).has_value() && kiln.pins.open(10, 6).error() == Error::not_now, "as many as it gives");
    (void)kiln.pins.at(8)->transfers.submit(1, {});
    pass();
    check((*lamp)->level.now() && (*lamp)->level.now()->high && (*lamp)->changed.next().has_value(), "what was said to it at once is done");
    auto ended = kiln.pins.next();
    check(ended && ended->number == 8 && ended->why == Error::no_such && !kiln.pins.next(), "one that is not given is told so, once");
    const auto refused = kiln.pins.at(8)->transfers.next();
    check(refused && !refused->result && refused->result.error() == Error::no_such, "and answers all it holds");
    check(kiln.pins.at(8)->transfers.submit(2, {}).error() == Error::no_such && kiln.pins.at(8)->level.set({}).error() == Error::no_such, "and takes nothing more");
    kiln.pins.done(8);
    check(!kiln.pins.at(8), "then its number is free");
    (void)kiln.pins.at(9)->transfers.submit(1, place(0, "pin"));
    kiln.pins.done(9);
    check(kiln.pins.open(9, 5).error() == Error::bad_value, "one that was given back is not free before that is told");
    pass();
    ended = kiln.pins.next();
    check(ended && ended->number == 9 && ended->why == Error::gone && !kiln.pins.at(9) && maker.put_in_order == 1, "its provider has put it in order");
    check(kiln.pins.open(9, 5).has_value(), "and the number is used again");
    check(!kiln.pins.at(9)->level.now() && !kiln.pins.at(9)->level.ended(), "by another object");
    pass();
    check(kiln.pins.at(9)->level.now().has_value() && !kiln.pins.at(9)->transfers.next(), "a new one, with nothing of the old");

    // ---- bytes
    std::string sent, got;
    for (int i = 0; i < 400; ++i) sent += static_cast<char>('a' + i % 26);
    std::size_t written = 0;
    std::array<std::byte, 1> one{};
    check(kiln.line.sent() && kiln.line.write(bytes("-")) == 1 && !kiln.line.sent(), "what was written has not gone yet");
    pass();
    check(kiln.line.sent() && kiln.line.came() == 1 && kiln.line.read(one) == 1, "and then it has");
    for (int turns = 0; got.size() < sent.size() && turns < 1000; ++turns) {
        written += kiln.line.write(std::as_bytes(std::span(sent)).subspan(written));
        pass();
        std::array<std::byte, 9> some{};
        for (std::size_t n = 0; (n = kiln.line.read(some)) != 0;) got += text(std::span(some).first(n));
    }
    check(got == sent, "bytes in their order, none lost where nobody reads for a while");
    pass();
    check(kiln.line.sent(), "and all have gone");
}

// What holds without a line.
void patterns() {
    where = "patterns";
    State<acme::Level> lamp;
    check(!lamp.now() && !lamp.next(), "nothing is known until it is told");
    lamp.refuse(Error::not_now);
    auto told = lamp.next();
    check(told && !told->value && told->refused == Error::not_now, "a refusal where nobody knows what is");
    lamp.refuse(Error::not_now), lamp.is({ true });
    told = lamp.next();
    check(told && told->value->high && told->refused == Error::not_now, "a refusal is told though something else was told since");
    (void)lamp.set({ false }), lamp.end(Error::gone);
    told = lamp.next();
    check(told && told->refused == Error::gone && told->value->high, "what was wanted is refused at the end");

    Exchange<acme::Level, std::uint32_t> exchange;
    int tells = 0;
    exchange.tell = { [](void* whom) { ++*static_cast<int*>(whom); }, &tells };
    (void)exchange.submit(1, {}), (void)exchange.submit(2, {}), (void)exchange.submit(3, {});
    check(exchange.take()->number == 1 && exchange.take()->number == 2 && tells == 0, "taken in their order");
    check(exchange.answer(1, 5u) && !exchange.answer(1, 6u) && !exchange.answer(3, 7u) && !exchange.answer(9, 7u) && tells == 1, "what was taken is answered once");
    exchange.end(Error::gone);
    check(!exchange.answer(2, 8u), "nor after the end");
    std::map<std::uint32_t, Result<std::uint32_t>> answers;
    while (const auto one = exchange.next()) check(answers.emplace(one->number, one->result).second, "once");
    check(answers.size() == 3 && answers.at(1) == 5u && answers.at(2).error() == Error::gone && answers.at(3).error() == Error::gone, "each that waits is answered at the end");

    Bytes<8> line;
    check(line.write(bytes("0123456789")) == 8 && line.room() == 0, "as many as there is room for");
    line.went(5);
    check(line.write(bytes("abcdefgh")) == 5 && text(line.waiting()) == "567" && text(line.waiting(3)) == "abcde" && line.waiting(1).size() == 2, "in their order, where they lie");
    std::ranges::copy(bytes("xy"), line.space().begin()), line.came(2);
    line.end(Error::gone);
    std::array<std::byte, 4> some{};
    check(line.read(some) == 2 && text(some).starts_with("xy") && line.write(bytes("z")) == 0 && line.sent(), "what came can be read after the end");
}

// A provider that holds less than its user.
struct Small : Here {
    using Bytes = openidl::Bytes<16>;
    template <class T> using Samples = openidl::Samples<T, 4>;
};

// A provider and a user with a line between them.
template <class Of = Kiln> struct Between {
    Memory mine{}, its{};
    Way to_provider, to_user;
    // Each says into the way the other hears, and has its own memory.
    struct End {
        static constexpr bool shares = false;
        Way* into;
        std::span<std::byte> bytes;
        bool say(std::span<const std::byte> message) { return into->say(message); }
        std::span<std::byte> memory(std::uint32_t number) { return number == 1 ? bytes : std::span<std::byte>(); }
    };
    End users{ &to_provider, mine }, providers{ &to_user, its };
    Of kiln{};
    Served<Of, End> served;
    Remote<Kiln, End> remote;
    Maker<Of> maker{ &kiln, its };
    bool broken = false;

    explicit Between(const Settled<Kiln>& settled = {}) : served(kiln, providers, { settled.first, settled.most, settled.members }), remote(users, settled) { maker.start(); }
    void once() {
        remote.step();
        while (!to_provider.said.empty()) broken |= !served.hear(to_provider.said.front()), to_provider.said.pop_front(), served.step();
        maker.step();
        served.step();
        while (!to_user.said.empty()) broken |= !remote.hear(to_user.said.front()), to_user.said.pop_front(), served.step();
    }
    void pass() { for (int i = 0; i < 24; ++i) once(); }
};
using Apart = Between<>;

void here() {
    where = "here";
    Memory memory{};
    Kiln kiln;
    Maker<> maker{ &kiln, memory };
    maker.start();
    program(kiln, memory, maker, [&] { for (int i = 0; i < 12; ++i) maker.step(); });
}
template <class Of = Kiln> void apart(std::uint32_t first, std::size_t most, std::size_t room) {
    where = std::format("apart, {} bytes there, from {}, {} bytes at most, room for {}", sizeof(Of), first, most, room);
    Settled<Kiln> settled;
    settled.first = first, settled.most = most;
    auto both = std::make_unique<Between<Of>>(settled);
    both->to_provider.room = both->to_user.room = room;
    program(both->remote.object, both->mine, both->maker, [&] { both->pass(); });
    check(!both->broken, "every message was one");
}

// One that always has something does not silence the others, and what an object answered comes before its end.
void turns() {
    where = "turns";
    Apart both;
    both.to_user.room = 1;
    both.pass();
    (void)both.remote->pins.open(4, 1), (void)both.remote->transfers.submit(1, {});
    std::optional<Answered<acme::Transfer, std::uint32_t>> answered;
    const auto once = [&] {
        both.remote.step();
        while (!both.to_provider.said.empty()) both.broken |= !both.served.hear(both.to_provider.said.front()), both.to_provider.said.pop_front();
        for (int i = 0; i < 8; ++i) both.kiln.inside.put({});
        both.served.step();
        both.broken |= !both.remote.hear(both.to_user.said.front()), both.to_user.said.pop_front();
        while (both.remote->inside.next()) {}
    };
    once();
    both.maker.step();
    for (int i = 0; i < 12 && !answered; ++i) once(), answered = both.remote->transfers.next();
    check(answered.has_value(), "an answer comes among samples without end");
    for (int i = 0; i < 12; ++i) once();
    Pin& pin = *both.maker.pins.at(4);
    Pin& there = *both.remote->pins.at(4);
    (void)there.transfers.submit(5, {}), (void)there.transfers.submit(6, {});
    both.remote.step();
    for (int i = 0; i < 4; ++i) once();
    const auto asked = pin.transfers.take();
    pin.transfers.answer(asked->number, {});
    both.kiln.pins.end(4, Error::gone);
    std::optional<Gone> ended;
    std::map<std::uint32_t, bool> answers;
    for (int i = 0; i < 20 && !ended; ++i) once(), ended = both.remote->pins.next();
    while (const auto one = there.transfers.next()) answers[one->number] = one->result.has_value();
    check(ended && answers == std::map<std::uint32_t, bool>{ { 5, true }, { 6, false } } && !both.broken, "what it answered comes before that it is no more");
}

// A member that ended by itself still answers each.
void alone() {
    where = "alone";
    Apart both;
    both.pass();
    both.kiln.transfers.end(Error::gone), both.kiln.pins.end(Error::gone), both.kiln.program.end(Error::damaged);
    (void)both.remote->transfers.submit(1, {}), (void)both.remote->pins.open(2, 1), (void)both.remote->program.set({ 1, 1 });
    both.pass();
    const auto answered = both.remote->transfers.next();
    const auto ended = both.remote->pins.next();
    const auto told = both.remote->program.next();
    check(answered && answered->result.error() == Error::gone && ended && ended->number == 2 && ended->why == Error::gone && told && told->refused == Error::damaged && !both.broken, "with the reason");
}

// The provider goes: each that waits is answered, each object is no more.
void goes() {
    where = "goes";
    Apart both;
    both.pass();
    (void)both.remote->transfers.submit(1, {}), (void)both.remote->pins.open(4, 1), (void)both.remote->pins.at(4)->transfers.submit(6, {});
    both.remote.end(Error::gone);
    auto answered = both.remote->transfers.next();
    check(answered && answered->result.error() == Error::gone && !both.remote->transfers.next(), "answered, once");
    answered.reset();
    const auto of_pin = both.remote->pins.at(4)->transfers.next();
    const auto ended = both.remote->pins.next();
    check(of_pin && of_pin->result.error() == Error::gone && ended && ended->number == 4 && !both.remote->pins.next(), "and told, once");
    check(both.remote->transfers.submit(2, {}).error() == Error::gone && both.remote->pins.open(5, 1).error() == Error::gone
              && both.remote->program.set({}).error() == Error::gone && both.remote->line.write(bytes("x")) == 0, "nothing is taken any more");
    // And its user goes: what it held is given back.
    Apart other;
    (void)other.remote->pins.open(4, 1);
    other.pass();
    other.served.gone();
    other.maker.step();
    check(other.maker.put_in_order == 1, "what a user held is put in order when it is gone");
}

// Two versions: the other side has fewer members.
void fewer() {
    where = "fewer";
    Settled<Kiln> settled;
    settled.members = { 4, 1 };
    Apart both(settled);
    both.pass();
    check(both.remote->program.now().has_value() && both.remote->transfers.submit(1, {}).has_value(), "what both have is there");
    check(both.remote->pins.open(1, 1).error() == Error::cannot && both.remote->line.write(bytes("x")) == 0 && both.remote->line.ended() == Error::cannot, "what one has not is at its end");
    both.pass();
    check(!both.broken, "and is not spoken of");
    settled.members = { 6, 1 };
    Apart more(settled);
    const auto pin = more.remote->pins.open(1, 1);
    more.pass();
    check(pin && (*pin)->level.now().has_value() && (*pin)->transfers.submit(1, {}).error() == Error::cannot && !more.broken, "also in an object that is given");
}

// What is no message ends the conversation; what is under way to an object that went does not.
void wrong() {
    where = "wrong";
    const auto message = [](auto... parts) {
        std::vector<std::byte> all(256);
        wire::Out out{ all };
        (wire::write(out, parts), ...);
        all.resize(out.bytes().size());
        return all;
    };
    using U = std::uint32_t;
    const auto provider_takes = [&](std::span<const std::byte> said) { Apart both; both.pass(); return both.served.hear(said); };
    const auto user_takes = [&](std::span<const std::byte> said) {
        Apart both;
        both.pass();
        (void)both.remote->transfers.submit(3, acme::Transfer{ {}, Room{ { 1, 0, 4 } } });
        both.remote.step();
        return both.remote.hear(said);
    };
    check(provider_takes(message(U{ 4 }, U{ 0 }, 1.0, 2.0)), "a value that is wanted");
    check(!provider_takes(message(U{ 4 }, U{ 0 }, 1.0)) && !provider_takes(message(U{ 4 }, U{ 0 }, 1.0, 2.0, true)), "cut short, or with something after it");
    check(!provider_takes(message(U{ 5 }, U{ 0 }, 1.0, 2.0)) && !provider_takes(message(U{ 0 }, U{ 0 })) && !provider_takes(message(U{ 512 }, U{ 0 })) && !provider_takes({}), "a number that is none of a user's");
    check(!provider_takes(message(U{ 12 }, U{ 0 }, U{ 1 }, Data{ { 1, 0, 2 } }, Room{}, std::uint8_t{})), "less than lies there");
    check(provider_takes(message(U{ 12 }, U{ 0 }, U{ 1 }, Data{ { 7, 0, 1 } }, Room{}, std::uint8_t{})), "a memory there is not: answered so");
    check(!provider_takes(message(U{ 20 }, U{ 0 }, std::array<std::uint8_t, 65>{})), "more bytes than it has room for");
    check(provider_takes(message(U{ 256 }, U{ 77 }, true)), "an object that is not there is passed over");
    check(!provider_takes(message(U{ 16 }, U{ 0 }, U{ 0 }, U{ 1 })), "no object has the number 0");
    check(user_takes(message(U{ 9 }, U{ 0 }, std::int32_t{ 2 }, U{ 0 })) && !user_takes(message(U{ 9 }, U{ 0 }, std::int32_t{ 3 }, U{ 0 })), "a value the enumeration does not name");
    check(!user_takes(message(U{ 9 }, U{ 0 }, std::int32_t{ 2 }, U{ 9 }, std::array<char, 9>{})), "a text longer than it may be");
    check(user_takes(message(U{ 6 }, U{ 0 }, U{ 5 }, true, 1.0, 2.0)) && !user_takes(message(U{ 6 }, U{ 0 }, U{ 5 }, std::uint8_t{ 2 }, 1.0, 2.0)), "a bool is 0 or 1");
    {
        Apart both;
        check(!both.served.hear(message(U{ 20 }, U{ 0 }, 'x')), "bytes before there was room for any");
    }
    check(user_takes(message(U{ 6 }, U{ 0 }, U{ 99 }, false)) && !user_takes(message(U{ 6 }, U{ 0 }, U{ 0 }, false)), "a reason nobody knows is one; none is not");
    check(user_takes(message(U{ 13 }, U{ 0 }, U{ 3 }, U{ 0 }, U{ 4 }, U{ 4 }, U{ 0 })), "an answer and what was read");
    check(!user_takes(message(U{ 13 }, U{ 0 }, U{ 3 }, U{ 0 }, U{ 5 }, U{ 5 }, U{ 0 }, true)), "more than there is room for");
    check(!user_takes(message(U{ 13 }, U{ 0 }, U{ 4 }, U{ 6 })), "an answer to what was not asked");
    check(!user_takes(message(U{ 17 }, U{ 0 }, U{ 5 }, U{ 6 })), "the end of an object there is not");
    {
        Apart both;
        both.pass();
        (void)both.remote->pins.open(5, 1);
        check(!both.remote.hear(message(U{ 17 }, U{ 0 }, U{ 5 }, U{ 6 })), "nor of one that it was not told of yet");
        check(both.remote.hear(message(U{ 257 }, U{ 5 }, true)) && !both.remote->pins.at(5)->level.now(), "what is said of it is passed over");
    }
    Settled<Kiln> small;
    small.most = 16;
    Apart both(small);
    both.pass();
    check(!both.served.hear(message(U{ 4 }, U{ 0 }, 1.0, 2.0)) && both.to_user.said.empty(), "two whose messages have no room do not talk");
}

// Whatever comes, nothing is read or written beside it, and what was asked is answered once at most.
void anything() {
    where = "anything";
    std::mt19937 random(7);
    int taken = 0;
    for (int turn = 0; turn < 4000; ++turn) {
        Apart both;
        std::vector<std::vector<std::byte>> said;
        both.to_provider.all = both.to_user.all = &said;
        both.pass();
        (void)both.remote->pins.open(3, 1), (void)both.remote->transfers.submit(1, acme::Transfer{ Data{ { 1, 0, 3 } }, Room{ { 1, 8, 8 } } });
        (void)both.remote->line.write(bytes("hello"));
        both.pass();
        for (int i = 0; i < 20; ++i) {
            auto one = said[random() % said.size()];
            for (std::uint32_t n = random() % 4; n != 0 && !one.empty(); --n) one[random() % one.size()] = std::byte(random() % (random() % 2 ? 256 : 8));
            if (random() % 4 == 0) one.resize(random() % (one.size() + 4));
            taken += random() % 2 ? both.served.hear(one) : both.remote.hear(one);
            both.once();
        }
    }
    check(taken > 1000, "some of them are messages");
}

}  // namespace

int main() {
    patterns();
    here();
    apart(0, 512, 2);
    apart(1024, 160, 1);
    apart(0, 512, 1000);
    apart<acme::Kiln<Small>>(0, 512, 2);
    turns();
    alone();
    goes();
    fewer();
    wrong();
    anything();
    std::println("members: {} held, {} failed; a kiln has {} bytes here, {} as a remote, and its provider keeps {}", held, failures, sizeof(Kiln), sizeof(Remote<Kiln, Apart::End>), sizeof(Served<Kiln, Apart::End>));
    return failures == 0 ? 0 : 1;
}
