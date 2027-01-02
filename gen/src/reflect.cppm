// The program that reads an interface's declarations by C++26 reflection. It is
// compiled, not run: what it finds is the message of a `static_assert', so no
// linker, no loader and no program of the machine's is needed.
module mcpp.openlifa.openidl_gen:reflect;

import std;

namespace mcpp::openlifa::openidl_gen::detail {

// Before the author's text: the headers `import std;' stands for, and the one
// name of `openidl' a declaration may use.
inline constexpr std::string_view prelude = R"openidl(
#include <algorithm>
#include <any>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <exception>
#include <expected>
#include <filesystem>
#include <format>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <meta>
#include <mutex>
#include <optional>
#include <ranges>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <tuple>
#include <typeindex>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>
namespace openidl {
class Buffer {};
using Instant = std::chrono::nanoseconds;
struct Place { std::uint32_t memory = 0, offset = 0, length = 0; };
struct Data : Place {};
struct Room : Place {};
template <class T, std::size_t N> class Bounded {
public:
    constexpr Bounded() = default;
    constexpr Bounded(std::span<const T>) {}
    constexpr Bounded(std::string_view) requires std::same_as<T, char> {}
};
enum class Effect : std::uint32_t { read, reversible, irreversible, external };
inline constexpr Effect reversible = Effect::reversible, irreversible = Effect::irreversible, external = Effect::external;
struct InterfaceNote { const char* name; std::uint32_t version; };
consteval InterfaceNote interface(std::string_view name, std::uint32_t version) { return { std::define_static_string(name), version }; }
struct SummaryNote { const char* text; };
consteval SummaryNote summary(std::string_view text) { return { std::define_static_string(text) }; }
struct NamedNote {};
struct CarriedOutNote {};
inline constexpr NamedNote named{};
inline constexpr CarriedOutNote carried_out{};
template <std::size_t N = 64> struct Bytes {};
template <class T, std::size_t N = 8> struct Samples {};
template <class T> struct State {};
template <class Ask, class Answer, std::size_t N = 4> struct Exchange {};
template <class Key, class I, std::size_t N = 4> struct Gives {};
struct Here {
    using Bytes = openidl::Bytes<>;
    template <class T> using Samples = openidl::Samples<T>;
    template <class T> using State = openidl::State<T>;
    template <class Ask, class Answer, std::size_t N = 4> using Exchange = openidl::Exchange<Ask, Answer, N>;
    template <class Key, template <class> class I, std::size_t N = 4> using Gives = openidl::Gives<Key, I<Here>, N>;
};
}
)openidl";

// After it. `OPENIDL_SOURCE' is the path the author's text was given under.
inline constexpr std::string_view reader = R"openidl(
namespace openidl_reflect {

using std::meta::info;
constexpr auto everything = std::meta::access_context::unchecked();

consteval bool ours(info entity) {
    return std::string_view(std::meta::source_location_of(entity).file_name()) == OPENIDL_SOURCE;
}
consteval unsigned line_of(info entity) { return std::meta::source_location_of(entity).line(); }

consteval std::string number(unsigned long long value) {
    std::string digits;
    do {
        digits.insert(digits.begin(), static_cast<char>('0' + value % 10));
        value /= 10;
    } while (value != 0);
    return digits;
}

consteval std::string name_of(info entity) {
    return std::meta::has_identifier(entity) ? std::string(std::meta::identifier_of(entity)) : std::string("(unnamed)");
}
// `acme::Image': the namespaces and classes the entity is in, and its name.
consteval std::string qualified(info entity) {
    std::string result = name_of(entity);
    for (info scope = std::meta::parent_of(entity); scope != ^^::; scope = std::meta::parent_of(scope))
        result = name_of(scope) + "::" + result;
    return result;
}
consteval bool in_library(info entity) {
    for (info scope = entity; scope != ^^::; scope = std::meta::parent_of(scope)) {
        if (!std::meta::has_identifier(scope)) continue;
        const std::string_view name = std::meta::identifier_of(scope);
        if (name == "std" || name.starts_with("__")) return true;
    }
    return false;
}
consteval bool in_unnamed(info entity) {
    for (info scope = std::meta::parent_of(entity); scope != ^^::; scope = std::meta::parent_of(scope))
        if (!std::meta::has_identifier(scope)) return true;
    return false;
}

consteval std::vector<info> functions_of(info type) {
    std::vector<info> result;
    for (info member : std::meta::members_of(type, everything))
        if (std::meta::is_function(member) && std::meta::is_virtual(member) && !std::meta::is_destructor(member))
            result.push_back(member);
    return result;
}

template <class T> consteval std::optional<T> noted(info entity) {
    for (info note : std::meta::annotations_of(entity))
        if (std::meta::remove_cv(std::meta::type_of(note)) == std::meta::dealias(^^T)) return std::meta::extract<T>(note);
    return std::nullopt;
}
// A type as a description writes it (clause 4), of those an interface as members has.
consteval std::string spelled(info type) {
    type = std::meta::dealias(type);
    if (type == std::meta::dealias(^^openidl::Instant)) return "openidl::Instant";
    if (type == ^^void) return "void";
    if (type == ^^bool) return "bool";
    if (type == ^^char) return "char";
    if (type == ^^float) return "float";
    if (type == ^^double) return "double";
    if (std::meta::is_integral_type(type)) return (std::meta::is_signed_type(type) ? "std::int" : "std::uint") + number(std::meta::size_of(type) * 8) + "_t";
    if (std::meta::is_class_type(type) && std::meta::has_template_arguments(type)) {
        const info form = std::meta::template_of(type);
        const std::vector<info> arguments = std::meta::template_arguments_of(type);
        if (form == ^^std::optional) return "std::optional<" + spelled(arguments[0]) + ">";
        if (form == ^^std::array || form == ^^openidl::Bounded)
            return (form == ^^std::array ? "std::array<" : "openidl::Bounded<") + spelled(arguments[0]) + ", " + number(std::meta::extract<std::size_t>(arguments[1])) + ">";
        if (const auto name = noted<openidl::InterfaceNote>(type)) return std::string(name->name) + "@" + number(name->version);
        return std::string(std::meta::display_string_of(type));
    }
    return std::meta::is_class_type(type) || std::meta::is_enum_type(type) ? qualified(type) : std::string(std::meta::display_string_of(type));
}

// The most bytes a value of an interface as members has, as `openidl::wire::most_of' says it.
consteval std::size_t width(info type) {
    type = std::meta::dealias(type);
    if (type == ^^void) return 0;
    if (type == ^^openidl::Data || type == ^^openidl::Room) return 12;
    if (type == std::meta::dealias(^^openidl::Instant) || !std::meta::is_class_type(type)) return std::meta::size_of(type);
    if (std::meta::has_template_arguments(type)) {
        const info form = std::meta::template_of(type);
        const std::vector<info> arguments = std::meta::template_arguments_of(type);
        if (!std::meta::is_type(arguments[0])) return 0;
        const std::size_t one = width(arguments[0]);
        if (form == ^^std::optional) return 1 + one;
        if (form == ^^std::array || form == ^^openidl::Bounded) return (form == ^^std::array ? 0 : 4) + std::meta::extract<std::size_t>(arguments[1]) * one;
        return 0;
    }
    std::size_t all = 0;
    for (info field : std::meta::nonstatic_data_members_of(type, everything)) all += width(std::meta::type_of(field));
    return all;
}

struct reading {
    std::string records;
    std::vector<std::string> refusals;
    std::vector<info> types;        // values and enumerations recorded
    std::vector<info> interfaces;   // interfaces recorded
    std::vector<info> walking;      // structures whose fields are being read
    std::vector<info> sizes;        // values found to have a greatest size
    bool sized = false;             // of an interface as members: a value has a greatest size (3.4)

    consteval void refuse(unsigned line, std::string what) {
        const std::string record = "X\t" + number(line) + "\t" + what + "\n";
        if (std::ranges::find(refusals, record) == refusals.end()) refusals.push_back(record);
    }

    // A value of clause 3.3; `where' is what has it, `line' where it is declared.
    consteval void value(info type, unsigned line, std::string where) {
        type = std::meta::dealias(type);
        const std::string spelled = std::string(std::meta::display_string_of(type));
        if (std::meta::is_const_type(type) || std::meta::is_volatile_type(type))
            return refuse(line, where + " is " + spelled + ": a value is not const or volatile (3.3)");
        if (std::meta::is_pointer_type(type) || std::meta::is_reference_type(type) || std::meta::is_array_type(type)
            || std::meta::is_function_type(type) || std::meta::is_member_pointer_type(type)
            || std::meta::is_union_type(type) || std::meta::is_void_type(type) || std::meta::is_null_pointer_type(type))
            return refuse(line, where + " is " + spelled + ": a pointer, reference, array, union or function is not a value (3.3)");
        if (std::meta::is_integral_type(type)) {
            if (type == ^^wchar_t || type == ^^char8_t || type == ^^char16_t || type == ^^char32_t || std::meta::size_of(type) > 8)
                return refuse(line, where + " is " + spelled + ": a wide or Unicode character type is not a value (3.3)");
            return;
        }
        if (std::meta::is_floating_point_type(type)) {
            if ((type != (^^float)) && (type != (^^double))) refuse(line, where + " is " + spelled + ": of the floating types float and double are values (3.3)");
            return;
        }
        if (std::meta::is_enum_type(type)) return enumeration(type, line, where);
        if (!std::meta::is_class_type(type)) return refuse(line, where + " is " + spelled + ": not a value (3.3)");
        if (sized && type == std::meta::dealias(^^openidl::Instant)) return;
        if (std::meta::has_template_arguments(type)) return container(type, line, where, spelled);
        if (type == std::meta::dealias(^^openidl::Buffer))
            return sized ? refuse(line, where + " is " + spelled + ": memory is named by openidl::Data and openidl::Room in an interface as members (3.4)") : void();
        if (sized && (type == ^^openidl::Data || type == ^^openidl::Room)) return;
        if (in_library(type)) return refuse(line, where + " is " + spelled + ": not a value (3.3)");
        structure(type, line, where);
    }

    consteval void container(info type, unsigned line, std::string where, std::string spelled) {
        const info form = std::meta::template_of(type);
        const std::vector<info> arguments = std::meta::template_arguments_of(type);
        const auto standard = [&](info templated, std::initializer_list<info> with) {
            return std::meta::substitute(templated, with);
        };
        if (sized && (form == ^^std::basic_string || form == ^^std::vector || form == ^^std::map))
            return refuse(line, where + " is " + spelled + ": it has no greatest size, as openidl::Bounded<T, N> has (3.4)");
        if (sized && form == ^^openidl::Bounded) {
            if (std::meta::extract<std::size_t>(arguments[1]) == 0) return refuse(line, where + " is " + spelled + ": it holds something");
            return value(arguments[0], line, "an element of " + where);
        }
        if (form == ^^std::basic_string) {
            if (type == std::meta::dealias(^^std::string)) return;
        } else if (form == ^^std::vector) {
            if (std::meta::dealias(arguments[1]) == std::meta::dealias(standard(^^std::allocator, { arguments[0] })))
                return value(arguments[0], line, "an element of " + where);
        } else if (form == ^^std::optional) {
            return value(arguments[0], line, "the value of " + where);
        } else if (form == ^^std::array) {
            if (std::meta::extract<std::size_t>(arguments[1]) == 0) return refuse(line, where + " is " + spelled + ": an array has an element");
            return value(arguments[0], line, "an element of " + where);
        } else if (form == ^^std::map) {
            const info key = arguments[0], held = arguments[1];
            const info pair = standard(^^std::pair, { std::meta::add_const(key), held });
            if (std::meta::dealias(arguments[2]) == std::meta::dealias(standard(^^std::less, { key }))
                && std::meta::dealias(arguments[3]) == std::meta::dealias(standard(^^std::allocator, { pair }))) {
                value(key, line, "a key of " + where);
                return value(held, line, "a value of " + where);
            }
        }
        refuse(line, where + " is " + spelled + ": not a value (3.3)");
    }

    consteval void enumeration(info type, unsigned line, std::string where) {
        if (in_library(type) || !ours(type))
            return refuse(line, where + " is " + std::string(std::meta::display_string_of(type)) + ": not an enumeration of this description (3.3)");
        if (std::ranges::find(types, type) != types.end()) return;
        types.push_back(type);
        const unsigned at = line_of(type);
        if (!std::meta::has_identifier(type) || in_unnamed(type)) return refuse(at, "an enumeration that is a value has a name (3.3)");
        const info under = std::meta::dealias(std::meta::underlying_type(type));
        if (under == ^^bool || under == ^^char || under == ^^wchar_t || under == ^^char8_t || under == ^^char16_t || under == ^^char32_t)
            refuse(at, "enum " + qualified(type) + ": its integer is stated by width, and this one is not the same on every system (3.3)");
        records += "E\t" + qualified(type) + "\t" + number(at);
        for (info one : std::meta::enumerators_of(type)) records += "\t" + name_of(one);
        records += "\n";
    }

    consteval void structure(info type, unsigned line, std::string where) {
        const bool recorded = std::ranges::find(types, type) != types.end();
        if (std::ranges::find(walking, type) != walking.end()) return;
        if (recorded && (!sized || std::ranges::find(sizes, type) != sizes.end())) return;
        const std::string name = qualified(type);
        if (!ours(type)) return refuse(line, where + " is " + name + ": declared outside the description (3.3)");
        const unsigned at = line_of(type);
        if (!std::meta::has_identifier(type) || in_unnamed(type)) return refuse(at, "a structure that is a value has a name (3.3)");
        if (std::meta::is_polymorphic_type(type))
            return refuse(line, where + " is " + name + ": a class with virtual functions is an interface, taken by reference (3.2)");
        if (!std::meta::is_complete_type(type)) return refuse(at, "struct " + name + " is not complete (3.3)");
        if (!std::meta::is_aggregate_type(type)) return refuse(at, "struct " + name + " is not an aggregate (3.3)");
        if (!std::meta::bases_of(type, everything).empty()) return refuse(at, "struct " + name + " has a base class (3.3)");
        const std::vector<info> fields = std::meta::nonstatic_data_members_of(type, everything);
        if (fields.empty()) return refuse(at, "struct " + name + " has no field (3.3)");
        walking.push_back(type);
        std::string record = "V\t" + name + "\t" + number(at);
        for (info field : fields) {
            if (!std::meta::has_identifier(field) || std::meta::is_bit_field(field) || !std::meta::is_public(field)) {
                refuse(line_of(field), "struct " + name + ": a field is a public member with a name and no bit-field (3.3)");
                continue;
            }
            record += "\t" + name_of(field);
            value(std::meta::type_of(field), line_of(field), name + "::" + name_of(field));
            if (const auto summary = noted<openidl::SummaryNote>(field); summary && sized) {
                sentence(summary->text, line_of(field), name + "::" + name_of(field));
                records += "W\t" + name + "\t" + name_of(field) + "\t" + summary->text + "\n";
            }
        }
        walking.pop_back();
        if (sized) sizes.push_back(type);
        if (recorded) return;
        types.push_back(type);
        records += record + "\n";
    }

    consteval void sentence(std::string_view text, unsigned line, std::string where) {
        if (text.empty()) refuse(line, where + ": its summary is empty (3.4)");
        for (const char c : text)
            if (static_cast<unsigned char>(c) < 32 || c == 127) return refuse(line, where + ": its summary is one line (3.4)");
    }
    template <info Kind> consteval unsigned places(info type) {
        type = std::meta::dealias(type);
        if (type == Kind) return 1;
        if (!std::meta::is_class_type(type)) return 0;
        unsigned count = 0;
        if (std::meta::has_template_arguments(type)) {
            if (std::meta::template_of(type) == ^^std::basic_string || std::meta::template_of(type) == std::meta::template_of(std::meta::dealias(^^openidl::Instant))) return 0;
            // One that may not be there, or is there several times, is not one.
            const std::vector<info> arguments = std::meta::template_arguments_of(type);
            return std::meta::is_type(arguments[0]) ? 2 * places<Kind>(arguments[0]) : 0;
        }
        if (in_library(type) || !ours(type)) return 0;
        for (info field : std::meta::nonstatic_data_members_of(type, everything)) count += places<Kind>(std::meta::type_of(field));
        return count;
    }

    // An interface as members (3.4): its description, and what its notes say. What it reaches goes to `reached'.
    consteval std::string members(info type, std::vector<info>& reached) {
        const unsigned at = line_of(std::meta::template_of(type));
        const std::string name = qualified(std::meta::template_of(type));
        const openidl::InterfaceNote named = *noted<openidl::InterfaceNote>(type);
        const std::string_view stated = named.name;
        if (stated.empty() || named.version == 0
            || !std::ranges::all_of(stated, [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_' || c == '/'; }))
            refuse(at, name + ": its name is of small letters, digits, `.', `-', `_' and `/', and its version from 1 (3.4)");
        if (in_unnamed(std::meta::template_of(type))) refuse(at, "an interface is a class of a named namespace (3.4)");
        if (!std::meta::bases_of(type, everything).empty()) refuse(at, "interface " + name + " has a base class (3.4)");
        const bool first = std::ranges::find(interfaces, type) == interfaces.end();
        std::string block = "members " + std::string(stated) + "@" + number(named.version) + "\n", notes;
        walking.push_back(type);
        unsigned count = 0;
        for (info member : std::meta::nonstatic_data_members_of(type, everything)) {
            const unsigned line = line_of(member);
            const std::string what = name + "::" + name_of(member);
            const info held = std::meta::dealias(std::meta::type_of(member));
            const info form = std::meta::is_class_type(held) && std::meta::has_template_arguments(held) ? std::meta::template_of(held) : info{};
            const std::vector<info> arguments = form == info{} ? std::vector<info>{} : std::meta::template_arguments_of(held);
            const auto summary = noted<openidl::SummaryNote>(member);
            const bool pattern = form == ^^openidl::Bytes || form == ^^openidl::Samples || form == ^^openidl::State || form == ^^openidl::Exchange || form == ^^openidl::Gives;
            if (!pattern) {
                if (summary) refuse(line, what + " is " + std::string(std::meta::display_string_of(held)) + ": not a pattern of the side's (3.4)");
                continue;
            }
            if (!summary) {
                refuse(line, what + " has no summary, `[[=openidl::summary(...)]]' (3.4)");
                continue;
            }
            if (!std::meta::is_public(member)) refuse(line, what + " is not public (3.4)");
            sentence(summary->text, line, what);
            const openidl::Effect does = noted<openidl::Effect>(member).value_or(openidl::Effect::read);
            if (std::ranges::count(std::meta::annotations_of(member), std::meta::dealias(^^openidl::Effect), [](info note) { return std::meta::remove_cv(std::meta::type_of(note)); }) > 1)
                refuse(line, what + " has two effects (3.4)");
            const bool by_name = noted<openidl::NamedNote>(member).has_value(), carried = noted<openidl::CarriedOutNote>(member).has_value();
            if (carried && does != openidl::Effect::external) refuse(line, what + " is carried out, and its effect is not external (3.4)");
            std::string kind, types;
            std::size_t bytes = 0;
            const auto takes = [&](info value_type, std::string part, bool asks = false) {
                const std::size_t refused = refusals.size();
                value(value_type, line, part + " of " + what);
                if (refusals.size() == refused) bytes += width(value_type);
                reach(value_type, reached);
                const unsigned data = places<^^openidl::Data>(value_type), room = places<^^openidl::Room>(value_type);
                if (!asks && data + room != 0) refuse(line, part + " of " + what + " names memory: what is asked of an exchange does (3.4)");
                if (data > 1 || room > 1) refuse(line, part + " of " + what + ": at most one openidl::Data and one openidl::Room, and each there always (3.4)");
            };
            const auto at_once = [&](info n) {
                const std::size_t many = std::meta::extract<std::size_t>(n);
                if (many == 0 || many > 65535) refuse(line, what + ": from 1 to 65535 at once (3.4)");
                return number(many);
            };
            sized = true;
            if (form == ^^openidl::Bytes) kind = "bytes";
            else if (form == ^^openidl::Samples || form == ^^openidl::State) {
                kind = form == ^^openidl::Samples ? "samples" : "state";
                takes(arguments[0], "the value");
                types = "<" + spelled(arguments[0]) + ">";
            } else if (form == ^^openidl::Exchange) {
                kind = "exchange";
                takes(arguments[0], "what is asked", true);
                if (std::meta::dealias(arguments[1]) != ^^void) takes(arguments[1], "the answer");
                types = "<" + spelled(arguments[0]) + ", " + spelled(arguments[1]) + ", " + at_once(arguments[2]) + ">";
            } else {
                kind = "gives";
                takes(arguments[0], "the key");
                const info given = std::meta::dealias(arguments[1]);
                if (!std::meta::has_template_arguments(given) || !ours(std::meta::template_of(given)) || !noted<openidl::InterfaceNote>(given))
                    refuse(line, what + " gives " + std::string(std::meta::display_string_of(given)) + ": not an interface as members of this description (3.4)");
                else if (const info around = std::meta::parent_of(std::meta::template_of(given)); around != ^^:: && !std::meta::is_namespace(around))
                    refuse(line, what + " gives " + qualified(std::meta::template_of(given)) + ", a class of a class: an interface is a class of a namespace (3.4)");
                else if (std::ranges::find(walking, given) != walking.end()) refuse(line, what + " gives the interface it is in (3.4)");
                else if (std::ranges::find(reached, given) == reached.end()) reached.push_back(given);
                types = "<" + spelled(arguments[0]) + ", " + spelled(given) + ", " + at_once(arguments[2]) + ">";
            }
            sized = false;
            constexpr std::string_view effects[] = { "read", "reversible", "irreversible", "external" };
            const std::string effect(effects[static_cast<unsigned>(does)]);
            std::string shown = kind;
            shown[0] = static_cast<char>(shown[0] - 'a' + 'A');
            block += "  " + number(count) + " " + shown + types + " " + name_of(member);
            if (effect != "read") block += " " + effect;
            if (by_name) block += " named";
            if (carried) block += " carried out";
            block += "\n";
            notes += "N\t" + name + "\t" + name_of(member) + "\t" + kind + "\t" + effect + "\t" + (by_name ? "1" : "0") + "\t" + (carried ? "1" : "0") + "\t" + number(bytes) + "\t" + summary->text + "\n";
            ++count;
        }
        walking.pop_back();
        if (count == 0) refuse(at, "interface " + name + " has no member (3.4)");
        if (count > 64) refuse(at, "interface " + name + " has more than 64 members (3.4)");
        if (first) {
            interfaces.push_back(type);
            records += "M\t" + name + "\t" + number(at) + "\t" + std::string(stated) + "\t" + number(named.version) + "\n" + notes;
        }
        return block;
    }
    // The values and enumerations a value has in it, itself included.
    consteval void reach(info type, std::vector<info>& reached) {
        type = std::meta::dealias(type);
        if (!std::meta::is_enum_type(type) && !std::meta::is_class_type(type)) return;
        if (std::meta::is_class_type(type) && std::meta::has_template_arguments(type)) {
            const std::vector<info> arguments = std::meta::template_arguments_of(type);
            if (std::meta::is_type(arguments[0])) reach(arguments[0], reached);
            return;
        }
        if (in_library(type) || !ours(type) || std::ranges::find(reached, type) != reached.end()) return;
        reached.push_back(type);
        if (std::meta::is_class_type(type))
            for (info field : std::meta::nonstatic_data_members_of(type, everything)) reach(std::meta::type_of(field), reached);
    }
    // The blocks of clause 4, its own first.
    consteval void described(info type) {
        std::vector<info> reached;
        std::string own = members(type, reached);
        std::vector<std::string> blocks;
        for (std::size_t i = 0; i < reached.size(); ++i) {
            const info one = reached[i];
            if (std::meta::is_class_type(one) && std::meta::has_template_arguments(one)) blocks.push_back(members(one, reached));
            else if (std::meta::is_class_type(one)) {
                std::string block = "value " + qualified(one) + "\n";
                for (info field : std::meta::nonstatic_data_members_of(one, everything)) block += "  " + spelled(std::meta::type_of(field)) + " " + name_of(field) + "\n";
                blocks.push_back(block);
            } else {
                const info under = std::meta::dealias(std::meta::underlying_type(one));
                std::string block = "enum " + qualified(one) + " " + spelled(under) + "\n";
                for (info each : std::meta::enumerators_of(one)) {
                    block += "  " + name_of(each) + " = ";
                    const long long value = integer_of(each);
                    block += std::meta::is_signed_type(under) && value < 0 ? "-" + number(0 - static_cast<unsigned long long>(value)) : number(static_cast<unsigned long long>(value));
                    block += "\n";
                }
                blocks.push_back(block);
            }
        }
        std::ranges::sort(blocks);
        for (const std::string& block : blocks) own += block;
        for (char& c : own)
            if (c == '\n') c = '\x1f';
        records += "D\t" + qualified(std::meta::template_of(type)) + "\t" + own + "\n";
    }
    template <class T> static consteval long long held(info constant) { return static_cast<long long>(std::meta::extract<T>(constant)); }
    static consteval long long integer_of(info enumerator) {
        const info reader = std::meta::substitute(^^held, { std::meta::type_of(enumerator) });
        return std::meta::extract<long long (*)(info)>(reader)(std::meta::constant_of(enumerator));
    }

    consteval void interface(info type) {
        if (std::ranges::find(interfaces, type) != interfaces.end()) return;
        interfaces.push_back(type);
        const unsigned at = line_of(type);
        const std::string name = qualified(type);
        if (in_unnamed(type) || !std::meta::has_identifier(type)) return refuse(at, "an interface is a class of a named namespace (3.2)");
        if (std::meta::parent_of(type) != ^^:: && !std::meta::is_namespace(std::meta::parent_of(type)))
            refuse(at, "interface " + name + " is a class of a class: an interface is a class of a namespace (3.2)");
        if (std::meta::has_template_arguments(type)) return refuse(at, "interface " + name + " is a template (3.2)");
        if (!std::meta::bases_of(type, everything).empty()) refuse(at, "interface " + name + " has a base class (3.2)");
        if (!std::meta::nonstatic_data_members_of(type, everything).empty()) refuse(at, "interface " + name + " has a data member (3.2)");
        if (std::meta::is_final(type)) refuse(at, "interface " + name + " is final: the other side's object derives from it (3.2)");
        if (!std::meta::has_virtual_destructor(type)) refuse(at, "interface " + name + " has a destructor that is not virtual (3.2)");

        unsigned before_destructor = 0;
        bool destructor_seen = false;
        for (info member : std::meta::members_of(type, everything)) {
            if (!std::meta::is_function(member) || !std::meta::is_virtual(member)) continue;
            if (std::meta::is_destructor(member)) destructor_seen = true;
            else if (!destructor_seen) ++before_destructor;
        }
        if (!destructor_seen) before_destructor = 0;
        records += "I\t" + name + "\t" + number(at) + "\t" + number(before_destructor) + "\n";
        for (info function : functions_of(type)) one_function(name, function);
    }

    consteval void one_function(std::string owner, info function) {
        const unsigned at = line_of(function);
        if (!std::meta::has_identifier(function)) return refuse(at, owner + ": an operator or a conversion is not a function of an interface (3.2)");
        const std::string name = owner + "::" + name_of(function);
        if (!std::meta::is_public(function)) refuse(at, name + " is virtual and not public: the functions of an interface are its public virtual functions (3.2)");
        if (std::meta::is_noexcept(function)) refuse(at, name + " is noexcept: the other side may have ended (3.2)");
        if (std::meta::is_final(function)) refuse(at, name + " is final (3.2)");
        if (std::meta::is_lvalue_reference_qualified(function) || std::meta::is_rvalue_reference_qualified(function))
            refuse(at, name + " is qualified by & or && (3.2)");
        if (std::meta::is_vararg_function(std::meta::type_of(function))) refuse(at, name + " takes ... (3.2)");
        const info result = std::meta::dealias(std::meta::return_type_of(function));
        if (std::meta::is_reference_type(result)) refuse(at, name + " returns a reference: a function returns nothing or a value (3.2)");
        else if (result != ^^void) value(result, at, "the result of " + name);

        records += "F\t" + owner + "\t" + name_of(function) + "\t" + number(at) + "\t"
                   + number(std::meta::source_location_of(function).column()) + "\t" + (std::meta::is_const(function) ? "1" : "0")
                   + "\t" + (std::meta::is_pure_virtual(function) ? "1" : "0");
        std::vector<info> referred;
        unsigned index = 0;
        for (info parameter : std::meta::parameters_of(function)) {
            ++index;
            const std::string what = "parameter " + number(index) + " of " + name;
            records += "\t" + (std::meta::has_identifier(parameter) ? std::string(std::meta::identifier_of(parameter)) : std::string());
            const info type = std::meta::dealias(std::meta::type_of(parameter));
            if (std::meta::is_rvalue_reference_type(type)) {
                refuse(at, what + " is taken by &&: a value is taken by value or by reference to const (3.2)");
                continue;
            }
            const bool reference = std::meta::is_lvalue_reference_type(type);
            const info held = reference ? std::meta::dealias(std::meta::remove_reference(type)) : type;
            const info bare = std::meta::dealias(std::meta::remove_cv(held));
            if (reference && std::meta::is_class_type(bare) && std::meta::has_template_arguments(bare) && !in_library(bare)) {
                refuse(at, what + " is a template's specialisation: neither an interface nor a value is a template (3.2)");
                continue;
            }
            if (std::meta::is_class_type(bare) && std::meta::is_complete_type(bare) && std::meta::is_polymorphic_type(bare) && !in_library(bare)) {
                if (!reference) refuse(at, what + " takes an interface by value: an interface is taken by reference (3.2)");
                referred.push_back(bare);
                continue;
            }
            if (reference && !std::meta::is_const_type(held)) {
                refuse(at, what + " is taken by a reference that is not to const: a value is taken by value or by reference to const (3.2)");
                continue;
            }
            value(bare, at, what);
        }
        records += "\n";
        // Their blocks follow this interface's records, never among them.
        for (info other : referred) interface(other);
    }

    consteval void reach(info type, std::vector<std::string>& seen) {
        type = std::meta::dealias(std::meta::remove_cvref(type));
        if (std::meta::is_enum_type(type)) return add(type, seen);
        if (!std::meta::is_class_type(type) || type == std::meta::dealias(^^openidl::Buffer)) return;
        if (std::meta::has_template_arguments(type)) {
            const info form = std::meta::template_of(type);
            const std::vector<info> arguments = std::meta::template_arguments_of(type);
            if (form == ^^std::vector || form == ^^std::optional || form == ^^std::array) reach(arguments[0], seen);
            if (form == ^^std::map) {
                reach(arguments[0], seen);
                reach(arguments[1], seen);
            }
            return;
        }
        if (in_library(type) || std::ranges::find(seen, qualified(type)) != seen.end()) return;
        seen.push_back(qualified(type));
        if (std::meta::is_polymorphic_type(type)) reach_functions(type, seen);
        else
            for (info field : std::meta::nonstatic_data_members_of(type, everything)) reach(std::meta::type_of(field), seen);
    }
    consteval void add(info type, std::vector<std::string>& seen) {
        if (std::ranges::find(seen, qualified(type)) == seen.end()) seen.push_back(qualified(type));
    }
    consteval void reach_functions(info type, std::vector<std::string>& seen) {
        for (info function : functions_of(type)) {
            if (std::meta::dealias(std::meta::return_type_of(function)) != ^^void) reach(std::meta::return_type_of(function), seen);
            for (info parameter : std::meta::parameters_of(function)) reach(std::meta::type_of(parameter), seen);
        }
    }

    // Every class of the file with virtual functions is an interface, except an exception's.
    consteval void scope(info space) {
        for (info member : std::meta::members_of(space, everything)) {
            if (std::meta::is_namespace(member) && !std::meta::is_namespace_alias(member)) {
                if (!in_library(member)) scope(member);
                continue;
            }
            if (std::meta::is_class_template(member)) {
                // One whose only parameter is the side, and that has a name.
                if (!ours(member) || !std::meta::can_substitute(member, { ^^openidl::Here })) continue;
                const info type = std::meta::substitute(member, { ^^openidl::Here });
                if (std::meta::is_complete_type(type) && noted<openidl::InterfaceNote>(type)) described(type);
                continue;
            }
            if (!std::meta::is_type(member) || std::meta::is_type_alias(member) || !std::meta::is_class_type(member)) continue;
            if (!ours(member) || !std::meta::is_complete_type(member) || !std::meta::is_polymorphic_type(member)) continue;
            if (std::meta::is_base_of_type(^^std::exception, member)) continue;
            interface(member);
        }
    }
};

consteval std::string report() {
    reading found;
    found.scope(^^::);
    if (found.refusals.empty()) {
        for (info type : found.interfaces) {
            if (std::meta::has_template_arguments(type)) continue;
            std::vector<std::string> seen{ qualified(type) };
            found.reach_functions(type, seen);
            found.records += "R";
            for (const std::string& name : seen) found.records += "\t" + name;
            found.records += "\n";
        }
    }
    std::string all = found.records;
    for (const std::string& refusal : found.refusals) all += refusal;
    // In hexadecimal: a diagnostic writes it as it is.
    std::string encoded = "openidl-report:";
    for (const char c : all) {
        const auto byte = static_cast<unsigned char>(c);
        encoded += "0123456789abcdef"[byte >> 4];
        encoded += "0123456789abcdef"[byte & 15];
    }
    encoded += ";";
    return encoded;
}

}  // namespace openidl_reflect
// Stated once as data: a compiler may evaluate the message of an assertion once for each of its characters.
constexpr const char* openidl_reported = std::define_static_string(openidl_reflect::report());
static_assert(false, std::string_view(openidl_reported));
)openidl";

}  // namespace mcpp::openlifa::openidl_gen::detail
