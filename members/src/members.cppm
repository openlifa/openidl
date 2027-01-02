// openidl.members: an interface as members (SPEC.md, clause 3.4) --- the patterns, as a provider holds them and a user
// calls them, and the two halves of a conversation about them (5.1).
//
// Nothing here waits, allocates or throws. An object is of one thread, or of one loop.
export module openidl.members;

import std;
export import openidl.values;

// ------------------------------------------------------------ words
export namespace openidl {

/// Why something was not done (5.1). What an interface has to say beyond these is part of its answer.
enum class Error : std::uint32_t { no_such = 1, not_granted, not_now, bad_value, cannot, gone, damaged };
template <class T = void> using Result = std::expected<T, Error>;
constexpr Error error_of(std::uint32_t reason) {
    return reason >= 1 && reason <= std::to_underlying(Error::damaged) ? static_cast<Error>(reason) : Error::cannot;
}

/// What using a member does, by openas's classes (openas 3.1).
enum class Effect : std::uint32_t { read, reversible, irreversible, external };
enum class Pattern : std::uint32_t { bytes, exchange, samples, state, gives };

/// The notes of a declaration. They are read by the generator, and by a compiler that has annotations; the
/// module that is generated has them as comments.
template <std::size_t N> struct InterfaceNote {
    char name[N]{};
    std::uint32_t version = 1;
};
template <std::size_t N> consteval InterfaceNote<N> interface(const char (&name)[N], std::uint32_t version) {
    InterfaceNote<N> note{ {}, version };
    for (std::size_t i = 0; i < N; ++i) note.name[i] = name[i];
    return note;
}
template <std::size_t N> struct SummaryNote {
    char text[N]{};
};
template <std::size_t N> consteval SummaryNote<N> summary(const char (&text)[N]) {
    SummaryNote<N> note{};
    for (std::size_t i = 0; i < N; ++i) note.text[i] = text[i];
    return note;
}
inline constexpr Effect reversible = Effect::reversible, irreversible = Effect::irreversible, external = Effect::external;
struct NamedNote {};
struct CarriedOutNote {};
inline constexpr NamedNote named{};
inline constexpr CarriedOutNote carried_out{};

/// What the notes of a member say, and of a field of a value.
struct Member {
    std::string_view name, summary;
    Pattern pattern = Pattern::state;
    Effect effect = Effect::read;
    bool named = false, carried_out = false;
};
struct Field {
    std::string_view value, name, summary;
};
/// What the generator states of an interface: `name' and `version', `at' (a tuple of member pointers), `list' (a `Member'
/// for each), `fields' (a `Field' for each that has a sentence) and `description' (clause 4).
template <class I> struct Members;

template <class I> inline constexpr std::size_t count_of = std::tuple_size_v<std::remove_cvref_t<decltype(Members<I>::at)>>;

/// Each member with its place, as `std::integral_constant'.
template <class I, class F> constexpr void each(I& object, F&& f) {
    [&]<std::size_t... At>(std::index_sequence<At...>) {
        (f(std::integral_constant<std::size_t, At>{}, object.*std::get<At>(Members<I>::at)), ...);
    }(std::make_index_sequence<count_of<I>>{});
}

/// The bytes the values of a member have at most. What is generated holds them to those of the description: a `long' has not
/// the same width everywhere.
template <class M> consteval std::size_t width_of() {
    if constexpr (M::pattern == Pattern::bytes) return 0;
    else if constexpr (M::pattern == Pattern::exchange) return wire::most_of<typename M::Asks>() + wire::most_of<typename M::Answers>();
    else if constexpr (M::pattern == Pattern::gives) return wire::most_of<typename M::Keys>();
    else return wire::most_of<typename M::Value>();
}

/// That there is something: without content, more often than needed at times.
struct Tell {
    void (*run)(void*) = nullptr;
    void* whom = nullptr;
    inline void operator()() const {
        if (run) run(whom);
    }
};

}  // namespace openidl

namespace openidl {

// The first in goes first. Whoever puts has looked whether there is room.
template <class T, std::size_t N> class Queue {
    std::array<T, N> kept_{};
    std::size_t first_ = 0, count_ = 0;

public:
    [[nodiscard]] constexpr bool empty() const { return count_ == 0; }
    [[nodiscard]] constexpr bool full() const { return count_ == N; }
    constexpr void put(const T& one) { kept_[(first_ + count_++) % N] = one; }
    constexpr T& take() {
        --count_;
        return kept_[std::exchange(first_, (first_ + 1) % N)];
    }
    constexpr void clear() { count_ = 0; }
};

// Bytes in the order they came. Both spans are of those that lie together, and stay where they are until they have gone.
template <std::size_t N> class Ring {
    std::array<std::byte, N> kept_{};
    std::size_t first_ = 0, count_ = 0;

public:
    [[nodiscard]] constexpr std::size_t size() const { return count_; }
    [[nodiscard]] constexpr std::span<std::byte> space() {
        const std::size_t end = (first_ + count_) % N;
        return std::span(kept_).subspan(end, std::min(N - count_, N - end));
    }
    constexpr void came(std::size_t n) { count_ += n; }
    [[nodiscard]] constexpr std::span<const std::byte> waiting(std::size_t after) const {
        const std::size_t begin = (first_ + after) % N;
        return std::span(kept_).subspan(begin, std::min(count_ - after, N - begin));
    }
    constexpr void went(std::size_t n) { first_ = (first_ + n) % N, count_ -= n; }
    constexpr std::size_t put(std::span<const std::byte> from) {
        std::size_t done = 0;
        for (auto into = space(); done < from.size() && !into.empty(); into = space()) {
            const std::size_t n = std::min(into.size(), from.size() - done);
            for (std::size_t i = 0; i < n; ++i) into[i] = from[done + i];
            came(n), done += n;
        }
        return done;
    }
    constexpr std::size_t take(std::span<std::byte> into) {
        std::size_t done = 0;
        for (auto from = waiting(0); done < into.size() && !from.empty(); from = waiting(0)) {
            const std::size_t n = std::min(from.size(), into.size() - done);
            for (std::size_t i = 0; i < n; ++i) into[done + i] = from[i];
            went(n), done += n;
        }
        return done;
    }
};

struct Inner;  // what a half of a conversation uses of the patterns

}  // namespace openidl

// ------------------------------------------------------------ the patterns
export namespace openidl {

/// Bytes in order, each way on its own.
template <std::size_t N = 64> class Bytes {
    Ring<N> out_{}, in_{};
    std::optional<Error> ended_{};

public:
    static constexpr Pattern pattern = Pattern::bytes;
    static constexpr std::size_t most = N;
    Tell tell{}, tell_provider{};

    // ---- the user's
    /// How many were taken.
    std::size_t write(std::span<const std::byte> from) {
        const std::size_t n = ended_ ? 0 : out_.put(from);
        if (n) tell_provider();
        return n;
    }
    /// How many came.
    std::size_t read(std::span<std::byte> into) {
        const std::size_t n = in_.take(into);
        if (n) tell_provider();
        return n;
    }
    /// Whether all that were written have gone.
    [[nodiscard]] bool sent() const { return out_.size() == 0; }
    /// Of those that came, how many were not read yet; and how many a `write' takes now.
    [[nodiscard]] std::size_t came() const { return in_.size(); }
    [[nodiscard]] std::size_t room() const { return ended_ ? 0 : N - out_.size(); }
    [[nodiscard]] std::optional<Error> ended() const { return ended_; }

    // ---- the provider's
    /// Those that were written and lie together, leaving out the first `after' of them: they stay there until `went' says how
    /// many have gone, so that a device can read them where they are.
    [[nodiscard]] std::span<const std::byte> waiting(std::size_t after = 0) const { return out_.waiting(after); }
    [[nodiscard]] std::size_t written() const { return out_.size(); }
    void went(std::size_t n) { out_.went(n), tell(); }
    /// Where what comes can be written, and how many came there. Nothing comes where there is no space.
    [[nodiscard]] std::span<std::byte> space() { return in_.space(); }
    void came(std::size_t n) { in_.came(n), tell(); }
    std::size_t give(std::span<const std::byte> from) {
        const std::size_t n = in_.put(from);
        if (n) tell();
        return n;
    }
    /// It goes. What was written and has not gone is lost; what came can still be read.
    void end(Error why) {
        if (ended_) return;
        out_.went(out_.size()), ended_ = why;
        tell();
    }
};

/// What the provider has by itself. Of those that are not read in time the oldest go.
template <class T, std::size_t N = 8> class Samples {
    Queue<T, N> kept_{};
    std::uint32_t lost_ = 0, before_ = 0;
    std::optional<Error> ended_{};
    friend struct Inner;

public:
    static constexpr Pattern pattern = Pattern::samples;
    using Value = T;
    Tell tell{}, tell_provider{};

    // ---- the user's
    std::optional<T> next() {
        if (kept_.empty()) return std::nullopt;
        return kept_.take();
    }
    /// How many were not told, since the beginning.
    [[nodiscard]] std::uint32_t lost() const { return lost_ + before_; }
    [[nodiscard]] std::optional<Error> ended() const { return ended_; }

    // ---- the provider's
    void put(const T& value) {
        if (ended_) return;
        if (kept_.full()) kept_.take(), ++lost_;
        kept_.put(value);
        tell();
    }
    void end(Error why) {
        if (ended_) return;
        ended_ = why;
        tell();
    }
};

/// What was told of a state: what is, where it is known, and why what was wanted is refused.
template <class T> struct Told {
    std::optional<T> value{};
    std::optional<Error> refused{};
};

/// What is, and what is wanted. One value: the later of two holds.
template <class T> class State {
    std::optional<T> now_{}, wanted_{};
    std::optional<Told<T>> told_{};
    std::optional<Error> ended_{};

public:
    static constexpr Pattern pattern = Pattern::state;
    using Value = T;
    Tell tell{}, tell_provider{};

    // ---- the user's
    /// What was told last, and nothing until then.
    [[nodiscard]] const std::optional<T>& now() const { return now_; }
    /// What is wanted. Whether it is so then is told by `next'.
    Result<> set(const T& value) {
        if (ended_) return std::unexpected(*ended_);
        wanted_ = value;
        tell_provider();
        return {};
    }
    /// What was told since.
    std::optional<Told<T>> next() { return std::exchange(told_, std::nullopt); }
    [[nodiscard]] std::optional<Error> ended() const { return ended_; }

    // ---- the provider's
    std::optional<T> wanted() { return std::exchange(wanted_, std::nullopt); }
    void is(const T& value) {
        now_ = value;
        told_ = Told<T>{ value, told_ ? told_->refused : std::nullopt };
        tell();
    }
    void refuse(Error why) {
        told_ = Told<T>{ now_, why };
        tell();
    }
    /// It goes; what was wanted and not answered is refused.
    void end(Error why) {
        if (ended_) return;
        ended_ = why;
        if (wanted()) told_ = Told<T>{ now_, why };
        tell();
    }
};

/// What is asked under a number, and what is answered: `filled' says how many bytes of its room were written.
template <class Ask> struct Asked {
    std::uint32_t number = 0;
    Ask ask{};
};
template <class Ask, class Answer> struct Answered {
    std::uint32_t number = 0;
    Result<Answer> result{};
    std::uint32_t filled = 0;
    Ask ask{};
};

/// Something is asked under a number of the user's choosing, and answered exactly once. At most N at once.
template <class Ask, class Answer, std::size_t N = 4> class Exchange {
    enum class Stage : std::uint8_t { free, asked, taken, answered };
    std::array<Answered<Ask, Answer>, N> held_{};
    std::array<Stage, N> stage_{};
    Queue<std::uint16_t, N> asked_{}, answered_{};
    std::optional<Error> ended_{};
    friend struct Inner;

    [[nodiscard]] std::size_t at(std::uint32_t number) const {
        for (std::size_t i = 0; i < N; ++i)
            if (stage_[i] != Stage::free && held_[i].number == number) return i;
        return N;
    }
    Result<std::size_t> place(std::uint32_t number, const Ask& ask) {
        if (at(number) != N) return std::unexpected(Error::bad_value);
        for (std::size_t i = 0; i < N; ++i)
            if (stage_[i] == Stage::free) return held_[i].number = number, held_[i].ask = ask, i;
        return std::unexpected(Error::not_now);
    }
    void finish(std::size_t at, Result<Answer> result, std::uint32_t filled) {
        held_[at].filled = result ? filled : 0;
        held_[at].result = std::move(result);
        stage_[at] = Stage::answered;
        answered_.put(static_cast<std::uint16_t>(at));
    }

public:
    static constexpr Pattern pattern = Pattern::exchange;
    static constexpr std::size_t most = N;
    using Asks = Ask;
    using Answers = Answer;
    Tell tell{}, tell_provider{};

    // ---- the user's
    /// Whether there is room here. Whether it was taken is an answer like any other. The number is of none that is held.
    Result<> submit(std::uint32_t number, const Ask& ask) {
        if (ended_) return std::unexpected(*ended_);
        const auto i = place(number, ask);
        if (!i) return std::unexpected(i.error());
        stage_[*i] = Stage::asked;
        asked_.put(static_cast<std::uint16_t>(*i));
        tell_provider();
        return {};
    }
    std::optional<Answered<Ask, Answer>> next() {
        if (answered_.empty()) return std::nullopt;
        const std::size_t i = answered_.take();
        stage_[i] = Stage::free;
        return held_[i];
    }
    [[nodiscard]] std::optional<Error> ended() const { return ended_; }

    // ---- the provider's
    std::optional<Asked<Ask>> take() {
        if (asked_.empty()) return std::nullopt;
        const std::size_t i = asked_.take();
        stage_[i] = Stage::taken;
        return Asked<Ask>{ held_[i].number, held_[i].ask };
    }
    /// What was asked under the number, until it is answered.
    [[nodiscard]] const Ask* asked(std::uint32_t number) const {
        const std::size_t i = at(number);
        return i != N && stage_[i] != Stage::answered ? &held_[i].ask : nullptr;
    }
    /// The answer to what was taken; `filled', how many bytes of its room were written, is all of them where it is not said.
    /// False: it was not asked, or is answered.
    bool answer(std::uint32_t number, Result<Answer> result, std::optional<std::uint32_t> filled = {}) {
        const std::size_t i = at(number);
        if (i == N || stage_[i] != Stage::taken) return false;
        const Room* room = wire::place_in<Room>(held_[i].ask);
        const std::uint32_t whole = room ? room->length : 0;
        finish(i, std::move(result), std::min(filled.value_or(whole), whole));
        tell();
        return true;
    }
    /// It goes, and each that was asked and not answered is answered so.
    void end(Error why) {
        if (ended_) return;
        ended_ = why;
        asked_.clear();
        for (std::size_t i = 0; i < N; ++i)
            if (stage_[i] == Stage::asked || stage_[i] == Stage::taken) finish(i, std::unexpected(why), 0);
        tell();
    }
};

/// An object that is no more, and why.
struct Gone {
    std::uint32_t number = 0;
    Error why = Error::gone;
};
/// One that is wanted: it holds already what its user said meanwhile.
template <class Key, class I> struct Opened {
    std::uint32_t number = 0;
    Key key{};
    I* object = nullptr;
};

/// Objects of another interface, each for a key. At most N at once.
template <class Key, class I, std::size_t N = 4> class Gives {
    struct Slot {
        std::uint32_t number = 0;  // 0: free
        Key key{};
        bool taken = false, left = false, told_left = false, told = false;
        std::optional<Error> why{};
        I object{};
    };
    std::array<Slot, N> slots_{};
    Queue<std::uint16_t, N> asked_{}, ended_{};
    std::optional<Error> over_{};
    friend struct Inner;

    [[nodiscard]] Slot* find(std::uint32_t number) {
        for (Slot& slot : slots_)
            if (slot.number == number && number != 0) return &slot;
        return nullptr;
    }

public:
    static constexpr Pattern pattern = Pattern::gives;
    static constexpr std::size_t most = N;
    using Keys = Key;
    using Object = I;
    Tell tell{}, tell_provider{};

    // ---- the user's
    /// An object under a number of the user's choosing that is not 0. It is there at once; whether it is given is told by `next'
    /// only where it is not.
    Result<I*> open(std::uint32_t number, const Key& key) {
        if (over_) return std::unexpected(*over_);
        if (number == 0 || find(number)) return std::unexpected(Error::bad_value);
        for (std::size_t i = 0; i < N; ++i) {
            Slot& slot = slots_[i];
            if (slot.number != 0) continue;
            slot.number = number, slot.key = key;
            slot.taken = slot.left = slot.told_left = slot.told = false, slot.why.reset();
            std::destroy_at(&slot.object), std::construct_at(&slot.object);  // in its place: it may be large
            each(slot.object, [&](auto, auto& member) { member.tell = tell, member.tell_provider = tell_provider; });
            asked_.put(static_cast<std::uint16_t>(i));
            tell_provider();
            return &slot.object;
        }
        return std::unexpected(Error::not_now);
    }
    /// The object of that number, as long as it has not been given back.
    [[nodiscard]] I* at(std::uint32_t number) {
        Slot* slot = find(number);
        return slot ? &slot->object : nullptr;
    }
    /// Its user will not use it again. Its number is free when `next' has told that it is no more, too.
    void done(std::uint32_t number) {
        Slot* slot = find(number);
        if (!slot || slot->left) return;
        slot->left = true;
        if (slot->told) slot->number = 0;
        else if (!slot->why) tell_provider();
    }
    /// Which is no more, and why: once for each. What it still holds can be read until `done'.
    std::optional<Gone> next() {
        if (ended_.empty()) return std::nullopt;
        Slot& slot = slots_[ended_.take()];
        const Gone ended{ slot.number, *slot.why };
        slot.told = true;
        if (slot.left) slot.number = 0;
        return ended;
    }
    [[nodiscard]] std::optional<Error> ended() const { return over_; }

    // ---- the provider's
    std::optional<Opened<Key, I>> take() {
        if (asked_.empty()) return std::nullopt;
        Slot& slot = slots_[asked_.take()];
        slot.taken = true;
        return Opened<Key, I>{ slot.number, slot.key, &slot.object };
    }
    /// One whose user is done with it: the provider ends it when it has put things in order.
    std::optional<std::uint32_t> leaves() {
        for (Slot& slot : slots_)
            if (slot.number != 0 && slot.taken && slot.left && !slot.why && !slot.told_left) return slot.told_left = true, slot.number;
        return std::nullopt;
    }
    /// It is refused, or no more: its members end, and its user is told once.
    void end(std::uint32_t number, Error why) {
        Slot* slot = find(number);
        if (!slot || slot->why) return;
        each(slot->object, [&](auto, auto& member) { member.end(why); });
        slot->why = why;
        ended_.put(static_cast<std::uint16_t>(slot - slots_.data()));
        tell();
    }
    /// All of them go, and none is given any more.
    void end(Error why) {
        if (over_) return;
        over_ = why;
        asked_.clear();
        for (Slot& slot : slots_)
            if (slot.number != 0) end(slot.number, why);
        tell();
    }
};

/// The side that holds an interface's members in the object itself.
struct Here {
    using Bytes = openidl::Bytes<>;
    template <class T> using Samples = openidl::Samples<T>;
    template <class T> using State = openidl::State<T>;
    template <class Ask, class Answer, std::size_t N = 4> using Exchange = openidl::Exchange<Ask, Answer, N>;
    template <class Key, template <class> class I, std::size_t N = 4> using Gives = openidl::Gives<Key, I<Here>, N>;
};

/// Tells whoever uses the object, or whoever provides it, of every member.
template <class I> constexpr void tell_user(I& object, Tell tell) {
    each(object, [&](auto, auto& member) { member.tell = tell; });
}
template <class I> constexpr void tell_provider(I& object, Tell tell) {
    each(object, [&](auto, auto& member) { member.tell_provider = tell; });
}
/// The whole of it goes.
template <class I> constexpr void end(I& object, Error why) {
    each(object, [&](auto, auto& member) { member.end(why); });
}

}  // namespace openidl

// ------------------------------------------------------------ the conversation
namespace openidl {

struct Inner {
    template <class M> static std::uint32_t& before(M& samples) { return samples.before_; }
    template <class M> static auto& slots(M& gives) { return gives.slots_; }
    // An ask that is answered without the provider having seen it.
    template <class M, class Ask> static bool refuse(M& exchange, std::uint32_t number, const Ask& ask, Error why) {
        const auto i = exchange.place(number, ask);
        if (i) exchange.finish(*i, std::unexpected(why), 0);
        return i.has_value();
    }
    // Likewise an object.
    template <class M> static bool refuse(M& gives, std::uint32_t number, Error why) {
        if (gives.find(number)) return false;
        for (std::size_t i = 0; i < M::most; ++i) {
            auto& slot = gives.slots_[i];
            if (slot.number != 0) continue;
            slot.number = number, slot.why = why, slot.taken = true, slot.left = slot.told_left = slot.told = false;
            gives.ended_.put(static_cast<std::uint16_t>(i));
            return true;
        }
        return false;
    }
};

// The ranges of 256 numbers an interface and those it gives have.
template <class M> consteval std::uint32_t ranges_under();
template <class I> consteval std::uint32_t ranges() {
    return []<class... M, class S>(std::tuple<M S::*...>) { return (1u + ... + ranges_under<M>()); }(std::remove_cvref_t<decltype(Members<I>::at)>{});
}
template <class M> consteval std::uint32_t ranges_under() {
    if constexpr (M::pattern == Pattern::gives) return ranges<typename M::Object>();
    else return 0;
}

// What a half keeps of a member beside the member itself.
template <class I> struct Halves;
template <class M> struct Half {};
template <std::size_t N> struct Half<Bytes<N>> {
    std::uint32_t may = 0;    // so many more the other side has room for
    std::uint32_t under = 0;  // said, and not yet gone there
    std::uint32_t holds = 0;  // the other side may say so many more: it was told
    bool first = true, told = false;
};
template <class Key, class I, std::size_t N> struct Half<Gives<Key, I, N>> {
    std::array<Halves<I>, N> objects{};
};
template <class T> struct HalvesOf;
template <class... M, class S> struct HalvesOf<std::tuple<M S::*...>> { using type = std::tuple<Half<M>...>; };
template <class I> struct Halves { typename HalvesOf<std::remove_cvref_t<decltype(Members<I>::at)>>::type each{}; };

enum class Heard : std::uint8_t { no, yes, passed };
constexpr Heard heard(bool good) { return good ? Heard::yes : Heard::no; }

// The most a message without the content of memory has.
template <class I> consteval std::size_t greatest();
template <class M> consteval std::size_t greatest_of() {
    if constexpr (M::pattern == Pattern::bytes) return 8 + 1;
    else if constexpr (M::pattern == Pattern::samples) return 8 + 4 + wire::most_of<typename M::Value>();
    else if constexpr (M::pattern == Pattern::state) return 8 + 4 + 1 + wire::most_of<typename M::Value>();
    else if constexpr (M::pattern == Pattern::exchange)
        return 8 + 4 + std::max(wire::most_of<typename M::Asks>(), 4 + wire::most_of<typename M::Answers>() + 4);
    else return std::max(8 + 4 + std::max<std::size_t>(4, wire::most_of<typename M::Keys>()), greatest<typename M::Object>());
}
template <class I> consteval std::size_t greatest() {
    return []<class... M, class S>(std::tuple<M S::*...>) { return std::max({ greatest_of<M>()... }); }(std::remove_cvref_t<decltype(Members<I>::at)>{});
}

}  // namespace openidl

export namespace openidl {

/// What carries the messages of a conversation: whole, and in the order they were said.
template <class C> concept Carries = requires(C& carrier, std::span<const std::byte> message, std::uint32_t memory) {
    /// False: there is no room now, and nothing of it was taken.
    { carrier.say(message) } -> std::same_as<bool>;
    /// The memory of that number on this side; none where there is no such.
    { carrier.memory(memory) } -> std::same_as<std::span<std::byte>>;
    /// Whether the other side sees the same memory.
    { C::shares } -> std::convertible_to<bool>;
};

/// How many ranges of 256 numbers a conversation about the interface takes.
template <class I> inline constexpr std::uint32_t ranges_of = ranges<I>();

/// What two sides settled before they began: where the numbers of the conversation begin, the most bytes a message has, and
/// how many members the other side has of the interface of each range.
template <class I> struct Settled {
    std::uint32_t first = 0;
    std::size_t most = ~std::size_t{ 0 };
    std::array<std::uint32_t, ranges_of<I>> members = [] {
        std::array<std::uint32_t, ranges_of<I>> all{};
        all.fill(64);
        return all;
    }();
};

}  // namespace openidl

namespace openidl {

// One half of a conversation: of whoever provides the object, or of whoever uses it from elsewhere.
template <class I, class Carrier, bool Provides, std::size_t Most> class Talk {
    static_assert(Most >= greatest<I>(), "openidl: a message of this interface has more bytes");
    using Numbers = Settled<I>;

    Carrier& carrier_;
    Numbers settled_;
    Halves<I> halves_{};
    std::array<std::byte, Most> message_{};
    std::size_t waits_ = 0;      // the bytes of one that had no room
    std::uint32_t turn_ = 0;     // whose turn it is, so that none that always has something silences the others
    std::uint32_t passes_ = 0;

    static constexpr std::uint32_t range = 256;

    [[nodiscard]] std::size_t most() const { return std::min(settled_.most, Most); }

    // ---- saying
    wire::Out begin(std::uint32_t number, std::uint32_t of) {
        wire::Out out{ std::span(message_).first(most()) };
        wire::write(out, settled_.first + number);
        wire::write(out, of);
        return out;
    }
    bool over(const wire::Out& out) {
        waits_ = out.bytes().size();
        return true;
    }

    // Each says at most one message, and whether it did.
    template <std::size_t N> bool says(Bytes<N>& bytes, Half<Bytes<N>>& half, std::uint32_t number, std::uint32_t of) {
        const std::size_t has = Provides ? N - bytes.written() : N - bytes.came();
        const auto room = static_cast<std::uint32_t>(has - half.holds);
        // Little by little where there is much, and at once where the last has gone.
        if (!bytes.ended() && (!half.told || (room != 0 && (room * 2 >= N || has == N)))) {
            half.told = true, half.holds += room;
            auto out = begin(number + (Provides ? 3 : 2), of);
            wire::write(out, room);
            return over(out);
        }
        if (half.may == 0) return false;
        auto out = begin(number + (Provides ? 1 : 0), of);
        auto into = out.left();
        into = into.first(std::min<std::size_t>(into.size(), half.may));
        if constexpr (Provides) {
            const std::size_t n = bytes.read(into);
            if (n == 0) return false;
            out.put(n), half.may -= static_cast<std::uint32_t>(n);
        } else {
            if (half.under == bytes.written()) return false;
            const auto from = bytes.waiting(half.under);
            const std::size_t n = std::min(from.size(), into.size());
            out.raw(from.first(n));
            half.may -= static_cast<std::uint32_t>(n), half.under += static_cast<std::uint32_t>(n);
        }
        return over(out);
    }
    template <class T, std::size_t N> bool says(Samples<T, N>& samples, Half<Samples<T, N>>&, std::uint32_t number, std::uint32_t of) {
        if constexpr (!Provides) return false;
        else {
            const auto value = samples.next();
            if (!value) return false;
            auto out = begin(number + 1, of);
            wire::write(out, samples.lost());
            wire::write(out, *value);
            return over(out);
        }
    }
    template <class T> bool says(State<T>& state, Half<State<T>>&, std::uint32_t number, std::uint32_t of) {
        if constexpr (!Provides) {
            const auto value = state.wanted();
            if (!value) return false;
            auto out = begin(number, of);
            wire::write(out, *value);
            return over(out);
        } else {
            const auto told = state.next();
            if (!told) return false;
            auto out = begin(number + (told->refused ? 2 : 1), of);
            if (told->refused) wire::write(out, std::to_underlying(*told->refused)), wire::write(out, told->value);
            else wire::write(out, *told->value);
            return over(out);
        }
    }
    template <class Ask, class Answer, std::size_t N>
    bool says(Exchange<Ask, Answer, N>& exchange, Half<Exchange<Ask, Answer, N>>&, std::uint32_t number, std::uint32_t of) {
        if constexpr (!Provides) {
            while (const auto asked = exchange.take()) {
                auto out = begin(number, of);
                wire::write(out, asked->number);
                wire::write(out, asked->ask);
                if (!carried(asked->ask, out)) {
                    exchange.answer(asked->number, std::unexpected(Error::bad_value));
                    continue;
                }
                return over(out);
            }
            return false;
        } else {
            const auto answered = exchange.next();
            if (!answered) return false;
            auto out = begin(number + 1, of);
            wire::write(out, answered->number);
            wire::write(out, answered->result ? 0u : std::to_underlying(answered->result.error()));
            if (answered->result) {
                if constexpr (!std::is_void_v<Answer>) wire::write(out, *answered->result);
                if constexpr (wire::has_place<Room, Ask>()) {
                    wire::write(out, answered->filled);
                    if constexpr (!Carrier::shares) {
                        const Room& room = *wire::place_in<Room>(answered->ask);
                        if (const auto bytes = within(carrier_.memory(room.memory), room)) out.raw(bytes->first(answered->filled));
                    }
                }
            }
            return over(out);
        }
    }
    // What lies in memory and goes along; false where there is no such place, or no message has room for it or for the answer.
    template <class Ask> bool carried(const Ask& ask, wire::Out& out) {
        if constexpr (wire::has_place<Room, Ask>()) {
            const Room& room = *wire::place_in<Room>(ask);
            if (!within(carrier_.memory(room.memory), room)) return false;
            if (!Carrier::shares && greatest<I>() + room.length > most()) return false;
        }
        if constexpr (wire::has_place<Data, Ask>()) {
            const Data& data = *wire::place_in<Data>(ask);
            const auto bytes = within(carrier_.memory(data.memory), data);
            if (!bytes) return false;
            if constexpr (!Carrier::shares) out.raw(*bytes);
        }
        return !out.full();
    }
    template <class Key, class J, std::size_t N>
    bool says(Gives<Key, J, N>& gives, Half<Gives<Key, J, N>>& half, std::uint32_t number, std::uint32_t of, std::uint32_t under, bool last) {
        auto& slots = Inner::slots(gives);
        if constexpr (!Provides) {
            if (const auto opened = gives.take()) {
                half.objects[at(slots, opened->number)] = {};
                each(*opened->object, [&](auto place, auto& member) {
                    if (place >= settled_.members[under]) member.end(Error::cannot);
                });
                auto out = begin(number, of);
                wire::write(out, opened->number);
                wire::write(out, opened->key);
                return over(out);
            }
        }
        // What an object still has to say comes before that it is no more.
        for (std::size_t i = 0; i < N; ++i)
            if (slots[i].number != 0 && slots[i].taken && says_all(slots[i].object, half.objects[i], under, slots[i].number, last || slots[i].why)) return true;
        if constexpr (!Provides) {
            if (const auto left = gives.leaves()) {
                auto out = begin(number + 2, of);
                wire::write(out, *left);
                return over(out);
            }
        } else if (const auto ended = gives.next()) {
            gives.done(ended->number);
            auto out = begin(number + 1, of);
            wire::write(out, ended->number);
            wire::write(out, std::to_underlying(ended->why));
            return over(out);
        }
        return false;
    }
    // The other side can only speak of an object it was told of.
    template <class M> static bool spoken_of(M& gives, std::uint32_t number) {
        for (const auto& slot : Inner::slots(gives))
            if (slot.number == number) return slot.taken;
        return false;
    }
    template <class Slots> static std::size_t at(const Slots& slots, std::uint32_t number) {
        std::size_t i = 0;
        while (slots[i].number != number) ++i;
        return i;
    }
    // `last': it ends, and says all it has without waiting for its turn.
    template <class J> bool says_all(J& object, Halves<J>& halves, std::uint32_t in, std::uint32_t of, bool last) {
        bool said = false;
        std::uint32_t under = in + 1;
        each(object, [&]<class M>(auto place, M& member) {
            const std::uint32_t mine = under;
            under += ranges_under<M>();
            if (said || place >= settled_.members[in]) return;
            const std::uint32_t number = in * range + static_cast<std::uint32_t>(place) * 4;
            if constexpr (M::pattern == Pattern::gives) said = says(member, std::get<place>(halves.each), number, of, mine, last);
            else {
                if (passes_++ < turn_ && !last) return;
                said = says(member, std::get<place>(halves.each), number, of);
                if (said) turn_ = passes_;
            }
        });
        return said;
    }

    // ---- hearing
    template <std::size_t N> Heard hears(Bytes<N>& bytes, Half<Bytes<N>>& half, std::uint32_t part, wire::In& in) {
        if (part == (Provides ? 2 : 3)) {
            std::uint32_t room = 0;
            if (!in.number(room) || !in.finished()) return Heard::no;
            if (!Provides && !half.first) {
                if (room > half.under) return Heard::no;
                half.under -= room;
                bytes.went(room);
            }
            half.first = false, half.may += room;
            return Heard::yes;
        }
        if (part != (Provides ? 0 : 1) || in.left().size() > half.holds) return Heard::no;
        const auto from = in.rest();
        half.holds -= static_cast<std::uint32_t>(from.size());
        if constexpr (Provides) return heard(bytes.write(from) == from.size() || bytes.ended());
        else return heard(bytes.give(from) == from.size());
    }
    template <class T, std::size_t N> Heard hears(Samples<T, N>& samples, Half<Samples<T, N>>&, std::uint32_t part, wire::In& in) {
        std::uint32_t lost = 0;
        T value{};
        if (Provides || part != 1 || !in.number(lost) || !wire::read(in, value) || !in.finished()) return Heard::no;
        Inner::before(samples) = lost;
        samples.put(value);
        return Heard::yes;
    }
    template <class T> Heard hears(State<T>& state, Half<State<T>>&, std::uint32_t part, wire::In& in) {
        if constexpr (Provides) {
            T value{};
            if (part != 0 || !wire::read(in, value) || !in.finished()) return Heard::no;
            if (const auto taken = state.set(value); !taken) state.refuse(taken.error());
            return Heard::yes;
        } else if (part == 1) {
            T value{};
            if (!wire::read(in, value) || !in.finished()) return Heard::no;
            state.is(value);
            return Heard::yes;
        } else {
            std::uint32_t reason = 0;
            std::optional<T> value;
            if (part != 2 || !in.number(reason) || reason == 0 || !wire::read(in, value) || !in.finished()) return Heard::no;
            if (value) state.is(*value);
            state.refuse(error_of(reason));
            return Heard::yes;
        }
    }
    template <class Ask, class Answer, std::size_t N>
    Heard hears(Exchange<Ask, Answer, N>& exchange, Half<Exchange<Ask, Answer, N>>&, std::uint32_t part, wire::In& in) {
        std::uint32_t number = 0;
        if (!in.number(number)) return Heard::no;
        if constexpr (Provides) {
            Ask ask{};
            if (part != 0 || !wire::read(in, ask)) return Heard::no;
            bool there = true;
            if constexpr (wire::has_place<Data, Ask>()) {
                const Data& data = *wire::place_in<Data>(ask);
                const auto into = within(carrier_.memory(data.memory), data);
                there = into.has_value();
                if constexpr (!Carrier::shares) {
                    const auto from = in.rest();
                    if (from.size() != data.length) return Heard::no;
                    if (there)
                        for (std::size_t i = 0; i < from.size(); ++i) (*into)[i] = from[i];
                }
            }
            if constexpr (wire::has_place<Room, Ask>()) {
                const Room& room = *wire::place_in<Room>(ask);
                there = there && within(carrier_.memory(room.memory), room) && (Carrier::shares || greatest<I>() + room.length <= most());
            }
            if (!in.finished()) return Heard::no;
            if (const auto ended = exchange.ended()) return heard(Inner::refuse(exchange, number, ask, *ended));
            return heard(there ? exchange.submit(number, ask).has_value() : Inner::refuse(exchange, number, ask, Error::bad_value));
        } else {
            std::uint32_t reason = 0, filled = 0;
            const Ask* ask = exchange.asked(number);
            if (part != 1 || ask == nullptr || !in.number(reason)) return Heard::no;
            if (reason != 0) return heard(in.finished() && exchange.answer(number, std::unexpected(error_of(reason))));
            Result<Answer> result{};
            if constexpr (!std::is_void_v<Answer>)
                if (!wire::read(in, *result)) return Heard::no;
            if constexpr (wire::has_place<Room, Ask>()) {
                const Room& room = *wire::place_in<Room>(*ask);
                if (!in.number(filled) || filled > room.length) return Heard::no;
                if constexpr (!Carrier::shares) {
                    const auto into = within(carrier_.memory(room.memory), room);
                    const auto from = in.rest();
                    if (!into || from.size() != filled) return Heard::no;
                    for (std::size_t i = 0; i < from.size(); ++i) (*into)[i] = from[i];
                }
            }
            return heard(in.finished() && exchange.answer(number, std::move(result), filled));
        }
    }
    template <class Key, class J, std::size_t N>
    Heard hears(Gives<Key, J, N>& gives, Half<Gives<Key, J, N>>& half, std::uint32_t part, wire::In& in) {
        std::uint32_t number = 0;
        if (!in.number(number) || number == 0) return Heard::no;
        if constexpr (Provides) {
            if (part == 2) {
                if (!in.finished()) return Heard::no;
                gives.done(number);
                return Heard::yes;
            }
            Key key{};
            if (part != 0 || !wire::read(in, key) || !in.finished()) return Heard::no;
            if (const auto ended = gives.ended()) return heard(Inner::refuse(gives, number, *ended));
            if (!gives.open(number, key)) return Heard::no;
            half.objects[at(Inner::slots(gives), number)] = {};
            return Heard::yes;
        } else {
            std::uint32_t reason = 0;
            if (part != 1 || !in.number(reason) || reason == 0 || !in.finished() || !spoken_of(gives, number)) return Heard::no;
            gives.end(number, error_of(reason));
            return Heard::yes;
        }
    }
    template <class J> Heard hears_all(J& object, Halves<J>& halves, std::uint32_t in, std::uint32_t mine, std::uint32_t number, std::uint32_t of, wire::In& from) {
        Heard result = number / range == in && of == mine ? Heard::no : Heard::passed;
        std::uint32_t under = in + 1;
        each(object, [&]<class M>(auto place, M& member) {
            const std::uint32_t begins = under;
            under += ranges_under<M>();
            if (number / range == in) {
                if (of == mine && number % range / 4 == place && place < settled_.members[in]) result = hears(member, std::get<place>(halves.each), number % 4, from);
            } else if constexpr (M::pattern == Pattern::gives) {
                if (number / range < begins || number / range >= under) return;
                auto& slots = Inner::slots(member);
                for (std::size_t i = 0; i < slots.size(); ++i)
                    if (result == Heard::passed && slots[i].number != 0 && !slots[i].why && (Provides || slots[i].taken))
                        result = hears_all(slots[i].object, std::get<place>(halves.each).objects[i], begins, slots[i].number, number, of, from);
            }
        });
        return result;
    }

protected:
    I& object_;
    Talk(I& object, Carrier& carrier, const Numbers& settled) : carrier_(carrier), settled_(settled), object_(object) {
        if constexpr (!Provides)
            each(object_, [&](auto place, auto& member) {
                if (place >= settled_.members[0]) member.end(Error::cannot);
            });
    }

public:
    Talk(const Talk&) = delete;
    Talk& operator=(const Talk&) = delete;

    /// Says what there is to say, as far as the carrier has room.
    void step() {
        while (most() >= greatest<I>()) {
            if (waits_ != 0) {
                if (!carrier_.say(std::span(message_).first(waits_))) return;
                waits_ = 0;
            }
            passes_ = 0;
            if (says_all(object_, halves_, 0, 0, false)) continue;
            if (std::exchange(turn_, 0) == 0) return;
        }
    }
    /// A message of the other side's. False: it cannot be one, or the two cannot talk, and the conversation ends.
    [[nodiscard]] bool hear(std::span<const std::byte> message) {
        wire::In in{ message };
        std::uint32_t number = 0, of = 0;
        if (most() < greatest<I>() || !in.number(number) || !in.number(of) || number < settled_.first || number - settled_.first >= ranges<I>() * range) return false;
        return hears_all(object_, halves_, 0, 0, number - settled_.first, of, in) != Heard::no;
    }
};

}  // namespace openidl

export namespace openidl {

/// The half of whoever provides the object: what its members have goes out, what its user says comes in. `Most' is how many bytes
/// a message can have here.
template <class I, class Carrier, std::size_t Most = 512> requires Carries<Carrier>
class Served : public Talk<I, Carrier, true, Most> {
public:
    Served(I& object, Carrier& carrier, const Settled<I>& settled = {}) : Talk<I, Carrier, true, Most>(object, carrier, settled) {}
    /// The user is gone: what it held is done with, and the provider puts it in order.
    void gone() {
        each(this->object_, [](auto, auto& member) {
            if constexpr (std::remove_cvref_t<decltype(member)>::pattern == Pattern::gives)
                for (auto& slot : Inner::slots(member))
                    if (slot.number != 0) member.done(slot.number);
        });
    }
};

template <class I> struct Object { I object{}; };

/// The half of whoever uses it from elsewhere. `object' is used as if its provider were here.
template <class I, class Carrier, std::size_t Most = 512> requires Carries<Carrier>
class Remote : public Object<I>, public Talk<I, Carrier, false, Most> {
public:
    explicit Remote(Carrier& carrier, const Settled<I>& settled = {}) : Talk<I, Carrier, false, Most>(this->object, carrier, settled) {}
    I* operator->() { return &this->object; }
    /// The provider is gone: each that was asked is answered so, and each object is no more.
    void end(Error why) { openidl::end(this->object, why); }
};

}  // namespace openidl
