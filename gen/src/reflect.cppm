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
namespace openidl { class Buffer {}; }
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

struct reading {
    std::string records;
    std::vector<std::string> refusals;
    std::vector<info> types;        // values and enumerations recorded
    std::vector<info> interfaces;   // interfaces recorded
    std::vector<info> walking;      // structures whose fields are being read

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
        if (std::meta::has_template_arguments(type)) return container(type, line, where, spelled);
        if (type == std::meta::dealias(^^openidl::Buffer)) return;
        if (in_library(type)) return refuse(line, where + " is " + spelled + ": not a value (3.3)");
        structure(type, line, where);
    }

    consteval void container(info type, unsigned line, std::string where, std::string spelled) {
        const info form = std::meta::template_of(type);
        const std::vector<info> arguments = std::meta::template_arguments_of(type);
        const auto standard = [&](info templated, std::initializer_list<info> with) {
            return std::meta::substitute(templated, with);
        };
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
        if (std::ranges::find(walking, type) != walking.end() || std::ranges::find(types, type) != types.end()) return;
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
        }
        walking.pop_back();
        types.push_back(type);
        records += record + "\n";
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
