// openidl.values: what the generator states of a value, and its bytes where there is no memory to allocate (SPEC.md,
// clauses 3.3, 3.4 and 5).
export module openidl.values;

import std;

export namespace openidl {

/// A structure that is a value: `name', `fields' (a tuple of member pointers) and `names' of them.
template <class T> struct Value;
/// An enumeration: `name', `values' and `names' of its enumerators.
template <class T> struct Enumeration;

/// Of the monotonic clock of who says it.
using Instant = std::chrono::nanoseconds;

/// Where bytes lie: in a memory both sides were given, by its number.
struct Place {
    std::uint32_t memory = 0, offset = 0, length = 0;
};
/// What the provider reads, and where it writes.
struct Data : Place {};
struct Room : Place {};

/// The bytes at a place of a memory; none where they are not all within it.
constexpr std::optional<std::span<std::byte>> within(std::span<std::byte> memory, const Place& place) {
    if (place.length > memory.size() || place.offset > memory.size() - place.length) return std::nullopt;
    return memory.subspan(place.offset, place.length);
}

/// At most N values, held in itself. `Bounded<char, N>' is a text.
template <class T, std::size_t N> class Bounded {
public:
    constexpr Bounded() = default;
    /// As many as there is room for.
    constexpr Bounded(std::span<const T> from) {
        for (const T& one : from)
            if (!add(one)) return;
    }
    constexpr Bounded(std::string_view text) requires std::same_as<T, char> : Bounded(std::span<const char>(text.data(), text.size())) {}
    constexpr bool add(const T& one) {
        if (size_ == N) return false;
        kept_[size_++] = one;
        return true;
    }
    constexpr void clear() { size_ = 0; }
    [[nodiscard]] constexpr std::size_t size() const { return size_; }
    [[nodiscard]] constexpr bool empty() const { return size_ == 0; }
    [[nodiscard]] constexpr const T& operator[](std::size_t at) const { return kept_[at]; }
    [[nodiscard]] constexpr const T* begin() const { return kept_.data(); }
    [[nodiscard]] constexpr const T* end() const { return kept_.data() + size_; }
    [[nodiscard]] constexpr std::string_view text() const requires std::same_as<T, char> { return { kept_.data(), size_ }; }

private:
    std::array<T, N> kept_{};
    std::size_t size_ = 0;
};

}  // namespace openidl

namespace openidl {

template <class T> struct Shape { static constexpr bool bounded = false, optional = false, array = false; };
template <class T, std::size_t N> struct Shape<Bounded<T, N>> {
    static constexpr bool bounded = true, optional = false, array = false;
    static constexpr std::size_t most = N;
    using Element = T;
};
template <class T> struct Shape<std::optional<T>> {
    static constexpr bool bounded = false, optional = true, array = false;
    using Element = T;
};
template <class T, std::size_t N> struct Shape<std::array<T, N>> {
    static constexpr bool bounded = false, optional = false, array = true;
    static constexpr std::size_t most = N;
    using Element = T;
};
template <class T> concept placed = std::same_as<T, Data> || std::same_as<T, Room> || std::same_as<T, Place>;
template <class> inline constexpr bool no_value = false;

// Each field of a structure, in order; false as soon as one is.
template <class T, class F> constexpr bool fields(T& value, F&& field) {
    return [&]<std::size_t... At>(std::index_sequence<At...>) {
        return (field(value.*std::get<At>(Value<std::remove_const_t<T>>::fields)) && ...);
    }(std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<decltype(Value<std::remove_const_t<T>>::fields)>>>{});
}

}  // namespace openidl

export namespace openidl::wire {

/// Writes into memory it was given; `full' once something had no room, and then nothing of the message counts.
class Out {
public:
    constexpr explicit Out(std::span<std::byte> into) : into_(into) {}
    constexpr void byte(std::byte one) {
        if (size_ < into_.size()) into_[size_++] = one;
        else full_ = true;
    }
    template <std::unsigned_integral U> constexpr void number(U value) {
        for (std::size_t i = 0; i < sizeof(U); ++i) byte(static_cast<std::byte>(static_cast<std::uint64_t>(value) >> (8 * i)));
    }
    constexpr void raw(std::span<const std::byte> bytes) {
        for (const std::byte one : bytes) byte(one);
    }
    /// What is left, and that so many bytes were put there.
    [[nodiscard]] constexpr std::span<std::byte> left() const { return into_.subspan(size_); }
    constexpr void put(std::size_t n) { size_ += n; }
    [[nodiscard]] constexpr std::span<const std::byte> bytes() const { return into_.first(size_); }
    [[nodiscard]] constexpr bool full() const { return full_; }

private:
    std::span<std::byte> into_;
    std::size_t size_ = 0;
    bool full_ = false;
};

/// Reads bytes that came from elsewhere. Each function says whether they were such a value.
class In {
public:
    constexpr explicit In(std::span<const std::byte> from) : left_(from) {}
    template <std::unsigned_integral U> constexpr bool number(U& value) {
        if (left_.size() < sizeof(U)) return false;
        std::uint64_t all = 0;
        for (std::size_t i = 0; i < sizeof(U); ++i) all |= std::uint64_t(std::to_integer<std::uint8_t>(left_[i])) << (8 * i);
        value = static_cast<U>(all);
        left_ = left_.subspan(sizeof(U));
        return true;
    }
    [[nodiscard]] constexpr std::span<const std::byte> left() const { return left_; }
    constexpr std::span<const std::byte> rest() { return std::exchange(left_, {}); }
    [[nodiscard]] constexpr bool finished() const { return left_.empty(); }

private:
    std::span<const std::byte> left_;
};

/// The bytes of a value (clause 5).
template <class T> constexpr void write(Out& out, const T& value) {
    if constexpr (std::same_as<T, bool>) out.number<std::uint8_t>(value ? 1 : 0);
    else if constexpr (std::same_as<T, Instant>) write(out, static_cast<std::int64_t>(value.count()));
    else if constexpr (std::is_enum_v<T>) write(out, static_cast<std::underlying_type_t<T>>(value));
    else if constexpr (std::integral<T>) out.number(static_cast<std::make_unsigned_t<T>>(value));
    else if constexpr (std::floating_point<T>) out.number(std::bit_cast<std::conditional_t<sizeof(T) == 4, std::uint32_t, std::uint64_t>>(value));
    else if constexpr (placed<T>) out.number(value.memory), out.number(value.offset), out.number(value.length);
    else if constexpr (Shape<T>::bounded) {
        out.number(static_cast<std::uint32_t>(value.size()));
        for (const auto& one : value) write(out, one);
    } else if constexpr (Shape<T>::array) {
        for (const auto& one : value) write(out, one);
    } else if constexpr (Shape<T>::optional) {
        write(out, value.has_value());
        if (value) write(out, *value);
    } else if constexpr (requires { Value<T>::fields; }) fields(value, [&](const auto& field) { return write(out, field), true; });
    else static_assert(no_value<T>, "openidl: not a value of an interface as members (3.4)");
}

/// False where the bytes are no such value: an enumeration has the values it names, and no other.
template <class T> constexpr bool read(In& in, T& value) {
    if constexpr (std::same_as<T, bool>) {
        std::uint8_t byte = 0;
        return in.number(byte) && byte <= 1 && (value = byte != 0, true);
    } else if constexpr (std::same_as<T, Instant>) {
        std::int64_t count = 0;
        return read(in, count) && (value = Instant(count), true);
    } else if constexpr (std::is_enum_v<T>) {
        std::underlying_type_t<T> integer{};
        if (!read(in, integer)) return false;
        for (const T one : Enumeration<T>::values)
            if (static_cast<std::underlying_type_t<T>>(one) == integer) return value = one, true;
        return false;
    } else if constexpr (std::integral<T>) {
        std::make_unsigned_t<T> bits = 0;
        return in.number(bits) && (value = static_cast<T>(bits), true);
    } else if constexpr (std::floating_point<T>) {
        std::conditional_t<sizeof(T) == 4, std::uint32_t, std::uint64_t> bits = 0;
        return in.number(bits) && (value = std::bit_cast<T>(bits), true);
    } else if constexpr (placed<T>) return in.number(value.memory) && in.number(value.offset) && in.number(value.length);
    else if constexpr (Shape<T>::bounded) {
        std::uint32_t size = 0;
        if (!in.number(size) || size > Shape<T>::most) return false;
        value.clear();
        for (std::uint32_t i = 0; i < size; ++i) {
            typename Shape<T>::Element one{};
            if (!read(in, one)) return false;
            value.add(one);
        }
        return true;
    } else if constexpr (Shape<T>::array) {
        for (auto& one : value)
            if (!read(in, one)) return false;
        return true;
    } else if constexpr (Shape<T>::optional) {
        bool there = false;
        if (!read(in, there)) return false;
        if (!there) return value.reset(), true;
        return read(in, value.emplace());
    } else if constexpr (requires { Value<T>::fields; }) return fields(value, [&](auto& field) { return read(in, field); });
    else static_assert(no_value<T>, "openidl: not a value of an interface as members (3.4)");
}

/// The most bytes a value of the type has.
template <class T> consteval std::size_t most_of() {
    if constexpr (std::is_void_v<T>) return 0;
    else if constexpr (std::same_as<T, bool>) return 1;
    else if constexpr (std::same_as<T, Instant>) return 8;
    else if constexpr (placed<T>) return 12;
    else if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) return sizeof(T);
    else if constexpr (Shape<T>::bounded) return 4 + Shape<T>::most * most_of<typename Shape<T>::Element>();
    else if constexpr (Shape<T>::array) return Shape<T>::most * most_of<typename Shape<T>::Element>();
    else if constexpr (Shape<T>::optional) return 1 + most_of<typename Shape<T>::Element>();
    else
        return []<class... F, class S>(std::tuple<F S::*...>) { return (most_of<F>() + ... + 0); }(std::remove_cvref_t<decltype(Value<T>::fields)>{});
}

/// The place of the kind in a value, of which it has at most one; none where it has none.
template <class Kind, class T> constexpr const Kind* place_in(const T& value) {
    if constexpr (std::same_as<T, Kind>) return &value;
    else if constexpr (requires { Value<T>::fields; }) {
        const Kind* found = nullptr;
        fields(value, [&](const auto& field) { return found = place_in<Kind>(field), found == nullptr; });
        return found;
    } else return nullptr;
}
template <class Kind, class T> consteval bool has_place() {
    if constexpr (std::same_as<T, Kind>) return true;
    else if constexpr (requires { Value<T>::fields; })
        return []<class... F, class S>(std::tuple<F S::*...>) { return (has_place<Kind, F>() || ...); }(std::remove_cvref_t<decltype(Value<T>::fields)>{});
    else return false;
}

}  // namespace openidl::wire
