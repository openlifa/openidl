// An interface as members, generated: its description is that of conformance/descriptions/, a conversation about it has the
// messages of conformance/messages.txt byte for byte, and a value has the same bytes and the same block in both forms.
import std;
import openidl;
import openidl.members;
import acme.kiln;
import both;

namespace {

int failures = 0;
void check(bool right, std::string_view what) {
    if (right) return;
    std::println("FAIL {}", what);
    ++failures;
}
std::string file(const std::string& name) {
    // `mcpp test' runs a test where it was started: this package.
    std::ifstream in("../../conformance/" + name, std::ios::binary);
    std::string text(std::istreambuf_iterator<char>(in), {});
    std::erase(text, '\r');
    return text;
}
std::string hex(std::span<const std::byte> bytes) {
    std::string out;
    for (const auto one : bytes) out += std::format("{:02x}", std::to_integer<unsigned>(one));
    return out;
}

using Kiln = acme::Kiln<openidl::Here>;
using Table = openidl::Members<Kiln>;
struct Other : openidl::Here { template <class T> using Samples = openidl::Samples<T, 3>; };

void tables() {
    const std::string wanted = file("descriptions/kiln.txt");
    if (wanted != Table::description) std::println("FAIL kiln.txt:\n{}", Table::description), ++failures;
    check(Table::name == "example.org/kiln" && Table::version == 1 && Table::list.size() == 7, "its name and its members");
    const auto& program = Table::list[1];
    check(program.name == "program" && program.summary == "heats to so much and holds it so long" && program.pattern == openidl::Pattern::state
              && program.effect == openidl::Effect::external && program.carried_out && !program.named, "what a member's notes say");
    check(Table::list[3].named && Table::list[0].effect == openidl::Effect::read, "one that a grant names, and one that is read");
    check(Table::fields.size() == 2 && Table::fields[0].value == "acme::Inside" && Table::fields[0].name == "celsius"
              && Table::fields[0].summary == "degrees Celsius; \"inside\", not [[outside]]", "what a field's notes say");
    // The same whatever side holds them.
    check(openidl::Members<acme::Kiln<Other>>::description == Table::description, "on every side");
    const auto as_members = openidl::Members<both::Marks<openidl::Here>>::description;
    const std::string_view as_class = openidl::Interface<both::Shown>::description;
    check(as_members.substr(as_members.find("enum ")) == as_class.substr(as_class.find("enum ")), "the values of both forms are described alike");
}

void values() {
    std::mt19937_64 random(3);
    for (int turn = 0; turn < 2000; ++turn) {
        both::Mark mark{ .at = { std::bit_cast<double>(random()), static_cast<std::int16_t>(random()) }, .colour = random() % 2 ? both::Colour::red : both::Colour::green };
        if (random() % 2) mark.to = both::Point{ 1.5, -2 };
        mark.seen[random() % 3] = true, mark.count = random(), mark.letter = static_cast<char>(random()), mark.weight = 0.5f;
        openidl::Writer out;
        out.put(mark);
        std::array<std::byte, 128> room{};
        openidl::wire::Out members{ room };
        openidl::wire::write(members, mark);
        both::Mark back{};
        openidl::wire::In in{ members.bytes() };
        check(!members.full() && out.bytes() == std::string(reinterpret_cast<const char*>(members.bytes().data()), members.bytes().size())
                  && members.bytes().size() <= openidl::wire::most_of<both::Mark>() && openidl::wire::read(in, back) && in.finished()
                  && back.count == mark.count && back.to.has_value() == mark.to.has_value(), "the bytes of both forms");
    }
}

// Who said what: the next line of the file.
std::vector<std::string> said;
struct Way {
    static constexpr bool shares = false;
    std::string who;
    std::array<std::byte, 64> bytes{};
    std::deque<std::vector<std::byte>> waits{};
    bool say(std::span<const std::byte> message) {
        said.push_back(std::format("{:8} | {}", who, hex(message)));
        waits.emplace_back(message.begin(), message.end());
        return true;
    }
    std::span<std::byte> memory(std::uint32_t number) { return number == 1 ? std::span<std::byte>(bytes) : std::span<std::byte>(); }
};

void conversation() {
    Kiln kiln;
    kiln.program.is({ 20, 0 });
    kiln.runs.is({});
    Way user{ .who = "user" }, provider{ .who = "provider" };
    openidl::Remote<Kiln, Way> remote(user);
    openidl::Served<Kiln, Way> served(kiln, provider);
    const auto pass = [&] {
        for (bool any = true; any;) {
            remote.step(), served.step();
            any = false;
            for (; !user.waits.empty(); user.waits.pop_front(), any = true) check(served.hear(user.waits.front()), "the provider takes it");
            for (; !provider.waits.empty(); provider.waits.pop_front(), any = true) check(remote.hear(provider.waits.front()), "the user takes it");
        }
    };
    const auto part = [&](std::string_view what, auto act) { said.push_back("# " + std::string(what)), act(), pass(); };
    part("what is, and how much room there is on the console", [] {});
    part("the user wants 600 degrees for 90 minutes; it is so, and heats with its door open", [&] {
        (void)remote->program.set({ 600, 90 }), pass();
        kiln.program.is(*kiln.program.wanted()), kiln.runs.is({ acme::Stage::heating, acme::Fault::door, { 1, 515 }, std::string_view("the door is open") });
    });
    part("3000 degrees are refused, and 600 still hold", [&] {
        (void)remote->program.set({ 3000, 1 }), pass();
        (void)kiln.program.wanted(), kiln.program.refuse(openidl::Error::bad_value);
    });
    part("the last of ten measurements: two were lost", [&] {
        for (int i = 0; i < 10; ++i) kiln.inside.put({ 20.5 + i, openidl::Instant(1'000'000'000LL * i) });
        for (int i = 0; i < 7; ++i) (void)kiln.inside.next();
    });
    part("memory: three bytes go with what is asked, and five of at most eight come back", [&] {
        std::ranges::copy(std::as_bytes(std::span("abc", 3)), user.bytes.begin());
        (void)remote->reads.submit(7, { openidl::Data{ { 1, 0, 3 } }, openidl::Room{ { 1, 16, 8 } } }), pass();
        std::ranges::copy(std::as_bytes(std::span("12345", 5)), provider.bytes.begin() + 16);
        check(kiln.reads.answer(kiln.reads.take()->number, {}, 5), "answered");
    });
    part("an answer with a value, and one that is refused; a place outside the memory is not asked for", [&] {
        (void)remote->writes.submit(1, { openidl::Data{ { 1, 60, 8 } }, {} }), pass();
        check(remote->writes.next()->result.error() == openidl::Error::bad_value, "here already");
        (void)remote->writes.submit(2, {}), pass();
        check(kiln.writes.answer(kiln.writes.take()->number, 9u), "answered"), pass();
        check(remote->writes.next()->result == 9u, "with its value");
        (void)remote->writes.submit(3, {}), pass();
        check(kiln.writes.answer(kiln.writes.take()->number, std::unexpected(openidl::Error::not_granted)), "answered");
    });
    part("contact 18 under the number 5, set at once; there is no contact 99", [&] {
        const auto contact = remote->contacts.open(5, 18);
        (void)(*contact)->high.set(true), (void)remote->contacts.open(6, 99), pass();
        const auto given = kiln.contacts.take(), other = kiln.contacts.take();
        kiln.contacts.end(other->number, openidl::Error::no_such);
        given->object->high.is(*given->object->high.wanted()), given->object->changed.put(true);
    });
    part("the user is done with it, and then it is no more", [&] {
        remote->contacts.done(5), pass();
        kiln.contacts.end(*kiln.contacts.leaves(), openidl::Error::gone);
    });
    part("bytes each way, and room again", [&] {
        (void)remote->console.write(std::as_bytes(std::span("stop\n", 5))), pass();
        kiln.console.went(5), (void)kiln.console.give(std::as_bytes(std::span("ok\n", 3)));
    });
    std::string all;
    for (const auto& line : said) all += line + "\n";
    if (const auto wanted = file("messages.txt"); wanted != all)
        std::println("FAIL messages.txt:\n{}", all), ++failures;
}

}  // namespace

// Both forms in one program: what each calls by a name is its own.
void together() {
    openidl::Gives<std::uint32_t, acme::Pin<openidl::Here>> gives;
    (void)gives.open(1, 1), gives.end(1, openidl::Error::gone);
    const std::optional<openidl::Gone> gone = gives.next();
    const auto side = openidl::Side::create();
    bool ended = false;
    try {
        (void)side->make<both::Shown>();
    } catch (const openidl::Ended&) {
        ended = true;
    }
    check(gone && gone->number == 1 && ended, "both forms in one program");
}

int main() {
    together();
    tables();
    values();
    conversation();
    std::println("members: {}", failures == 0 ? "ok" : "failed");
    return failures == 0 ? 0 : 1;
}
