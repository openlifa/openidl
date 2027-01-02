// The generated module: the author's lines as they were written, `import
// openidl;' among the imports, and the specialisations after them.
module mcpp.openlifa.openidl_gen:compose;

import std;
import :source;

namespace mcpp::openlifa::openidl_gen::detail {

inline constexpr std::string_view version = "0.3.0";
inline constexpr std::string_view marker = "\n// openidl-gen ";

struct function {
    std::string name;
    unsigned line = 0, column = 0;
    bool constant = false, pure = false;
    std::vector<std::string> parameter_names;
};
struct interface {
    std::string name;  // `acme::Filter'
    unsigned before_destructor = 0;
    std::vector<function> functions;
    std::vector<std::string> reached;  // the names of its description's blocks, its own first
};
struct type {
    bool enumeration = false;
    std::string name;
    std::vector<std::string> members;  // fields or enumerators
};
// An interface as members (3.4).
struct member {
    std::string name, pattern, effect;
    bool named = false, carried_out = false;
    unsigned width = 0;  // the bytes its values have at most
    std::string summary;
};
struct with_members {
    std::string name;  // `acme::Kiln'
    std::string stated;
    unsigned version = 1;
    std::vector<member> members;
    std::vector<std::string> description;  // its lines
};
struct field_note {
    std::string value, field, summary;
};
struct reading {
    std::vector<interface> interfaces;
    std::vector<with_members> as_members;
    std::vector<field_note> notes;
    std::vector<type> types;
    std::vector<std::pair<unsigned, std::string>> refusals;
};

// The namespace the declarations are in and the one their names are stated of:
// an earlier form of an interface is declared beside the current one, in a
// namespace of its own, under the names it was released with.
struct renaming {
    std::string declared_in, stated_as;
    [[nodiscard]] std::string operator()(const std::string& name) const {
        if (declared_in.empty() || !name.starts_with(declared_in + "::")) return name;
        return stated_as + name.substr(declared_in.size());
    }
    // What the marker line says of it, so that a carried file is of one renaming.
    [[nodiscard]] std::string note() const {
        return declared_in.empty() ? std::string() : " (" + declared_in + " stated as " + stated_as + ")";
    }
};

std::vector<std::string> split(std::string_view text, char at) {
    std::vector<std::string> parts;
    for (const auto part : text | std::views::split(at)) parts.emplace_back(std::string_view(part));
    return parts;
}

unsigned number(std::string_view text) {
    unsigned value = 0;
    std::from_chars(text.data(), text.data() + text.size(), value);
    return value;
}

// The records the reflecting program states (reflect.cppm).
reading records(std::string_view text) {
    reading result;
    for (const std::string& line : split(text, '\n')) {
        if (line.empty()) continue;
        const auto field = split(line, '\t');
        if (field[0] == "I") {
            result.interfaces.push_back({ field[1], number(field[3]), {}, {} });
        } else if (field[0] == "F") {
            function f{ field[2], number(field[3]), number(field[4]), field[5] == "1", field[6] == "1", {} };
            f.parameter_names.assign(field.begin() + 7, field.end());
            const auto owner = std::ranges::find(result.interfaces, field[1], &interface::name);
            if (owner != result.interfaces.end()) owner->functions.push_back(std::move(f));
        } else if (field[0] == "V" || field[0] == "E") {
            result.types.push_back({ field[0] == "E", field[1], { field.begin() + 3, field.end() } });
        } else if (field[0] == "R") {
            const auto owner = std::ranges::find(result.interfaces, field[1], &interface::name);
            if (owner != result.interfaces.end()) owner->reached.assign(field.begin() + 1, field.end());
        } else if (field[0] == "M") {
            result.as_members.push_back({ field[1], field[3], number(field[4]), {}, {} });
        } else if (field[0] == "N" || field[0] == "D") {
            const auto owner = std::ranges::find(result.as_members, field[1], &with_members::name);
            if (owner == result.as_members.end()) continue;
            if (field[0] == "N") owner->members.push_back({ field[2], field[3], field[4], field[5] == "1", field[6] == "1", number(field[7]), field[8] });
            else owner->description = split(field[2], '\x1f');
        } else if (field[0] == "W") {
            result.notes.push_back({ field[1], field[2], field[3] });
        } else if (field[0] == "X") {
            result.refusals.emplace_back(number(field[1]), field[2]);
        }
    }
    return result;
}

// `acme::Filter' in the parts a proxy is declared by.
struct place {
    std::string space;  // the namespace of the proxy: `acme::openidl_generated'
    std::string proxy;  // `Filter_proxy'
    [[nodiscard]] std::string qualified() const { return "::" + space + "::" + proxy; }
};
place proxy_of(std::string_view name) {
    const std::size_t at = name.rfind("::");
    if (at == std::string_view::npos) return { "openidl_generated", std::string(name) + "_proxy" };
    return { std::string(name.substr(0, at)) + "::openidl_generated", std::string(name.substr(at + 2)) + "_proxy" };
}

// The block names of one description in their order: the interface, then what it
// reaches by their first lines (clause 4).
std::vector<std::string> ordered(const reading& read, const interface& of, const renaming& as) {
    const auto first_line = [&](const std::string& name) {
        const auto value = std::ranges::find(read.types, name, &type::name);
        if (value == read.types.end()) return "interface " + as(name);
        return (value->enumeration ? "enum " + as(name) + " " : "value " + as(name));
    };
    std::vector<std::string> names = of.reached;
    if (names.empty()) return names;
    std::ranges::sort(names.begin() + 1, names.end(), {}, first_line);
    return names;
}

std::string quoted_list(const std::vector<std::string>& values) {
    std::string out;
    for (const auto& value : values) out += (out.empty() ? "\"" : ", \"") + value + "\"";
    return out;
}

// Each parameter with a name: the author's, or one given it.
std::vector<std::pair<std::string, std::string>> named(const std::vector<std::string>& written, const function& f) {
    std::vector<std::pair<std::string, std::string>> result;  // declaration, name
    for (std::size_t i = 0; i < written.size(); ++i) {
        std::string name = i < f.parameter_names.size() ? f.parameter_names[i] : std::string();
        std::string declaration = written[i];
        if (name.empty()) {
            name = std::format("openidl_a{}", i);
            declaration += " " + name;
        }
        result.emplace_back(std::move(declaration), std::move(name));
    }
    return result;
}

struct composed {
    std::string proxies, adapters, definitions;
    std::vector<std::pair<unsigned, std::string>> refusals;
};

// `acme::Filter' as `Filter'.
std::string last(std::string_view name) {
    const std::size_t at = name.rfind("::");
    return std::string(at == std::string_view::npos ? name : name.substr(at + 2));
}

// The proxy of one interface (declared before the specialisations, defined after
// them), the cases of its dispatch, and its adapter over another form of it: a
// class derived from the interface for each function, which forwards it where
// both forms take the same (`openidl::relay'), declares it pure where the other
// form has one of that name that does not, and says nothing of one it lacks.
void proxy(composed& out, const source& file, const interface& of, const renaming& as) {
    const place at = proxy_of(of.name);
    const std::string type = "::" + of.name;
    const std::string short_name = last(of.name);
    std::string declared, defined, cases, adapter;
    std::string chain = short_name + "_root<Openidl_to>";
    std::size_t number = 0;
    for (const function& f : of.functions) {
        ++number;
        const auto written = parameters_at(file, f.name, f.line, f.column);
        if (!written || written->size() != f.parameter_names.size()) {
            out.refusals.emplace_back(f.line, "the parameters of " + of.name + "::" + f.name
                + " are not written where they are declared (a macro?): write them out");
            continue;
        }
        const auto parameters = named(*written, f);
        std::string list, names, forwarded, arguments, stood_for;
        for (std::size_t i = 0; i < parameters.size(); ++i) {
            const auto& [declaration, name] = parameters[i];
            const std::string comma = i ? ", " : "";
            list += comma + declaration;
            names += ", " + name;
            forwarded += comma + "static_cast<decltype(" + name + ")&&>(" + name + ")";
            arguments += comma + std::format("::openidl::argument<openidl_f{}, {}>()", number, i);
            stood_for += std::format(", ::openidl::argument<{}_f{}, {}>()", short_name, number, i);
        }
        const std::string_view constant = f.constant ? "const " : "";
        adapter += std::format(
            "using {0}_f{1} = void({2});\n"
            "using {0}_r{1} = decltype(std::declval<{3}{4}&>().{5}({6}));\n"
            "struct {0}_probe{1} {{ int {5}; }};\n"
            "template <class T> struct {0}_lacks{1} : T, {0}_probe{1} {{}};\n"
            "template <class Openidl_to> inline constexpr int {0}_kind{1} =\n"
            "    requires(Openidl_to& openidl_o) {{ ::openidl::relay<{0}_r{1}>(&Openidl_to::{5}, openidl_o{7}); }} ? 1\n"
            "    : requires {{ &{0}_lacks{1}<Openidl_to>::{5}; }} ? 0 : 2;\n"
            "template <class Openidl_base, int> struct {0}_from{1} : Openidl_base {{ using Openidl_base::Openidl_base; }};\n"
            "template <class Openidl_base> struct {0}_from{1}<Openidl_base, 1> : Openidl_base {{\n"
            "    using Openidl_base::Openidl_base;\n"
            "    auto {5}({2}) {3}-> {0}_r{1} override {{\n"
            "        return ::openidl::relay_as<{0}_r{1}, decltype(&Openidl_base::earlier::{5})>(\n"
            "            [this](auto&&... openidl_a) -> decltype(auto) {{\n"
            "                return this->openidl_to->{5}(std::forward<decltype(openidl_a)>(openidl_a)...); }}{8});\n"
            "    }}\n"
            "}};\n"
            "template <class Openidl_base> struct {0}_from{1}<Openidl_base, 2> : Openidl_base {{\n"
            "    using Openidl_base::Openidl_base;\n"
            "    auto {5}({2}) {3}-> {0}_r{1} override = 0;\n"
            "}};\n",
            short_name, number, list, constant, type, f.name,
            [&] {
                std::string of_aliases;
                for (std::size_t i = 0; i < parameters.size(); ++i)
                    of_aliases += (i ? ", " : "") + std::format("::openidl::argument<{}_f{}, {}>()", short_name, number, i);
                return of_aliases;
            }(),
            stood_for, names);
        chain = std::format("{0}_from{1}<{2}, {0}_kind{1}<Openidl_to>>", short_name, number, chain);
        declared += std::format("    using openidl_f{} = void({});\n", number, list);
        declared += std::format("    using openidl_r{} = decltype(std::declval<{}{}&>().{}({}));\n", number, constant, type, f.name, arguments);
        declared += std::format("    auto {}({}) {}-> openidl_r{} override;\n", f.name, list, constant, number);
        defined += std::format("auto {}::{}({}) {}-> openidl_r{} {{\n", at.qualified(), f.name, list, constant, number);
        if (!f.pure)
            defined += std::format("    if (openidl_ref_.side().common(\"{}\", {}) < {}) return {}::{}({});\n", as(of.name),
                                   of.functions.size(), number, type, f.name, forwarded);
        defined += std::format("    return ::openidl::invoke<openidl_r{0}, openidl_f{0}>(openidl_ref_, {0}{1});\n}}\n", number, names);
        cases += std::format(
            "    case {0}: ::openidl::serve<Proxy::openidl_r{0}, Proxy::openidl_f{0}>(side, in, out, [&](auto&&... a) -> decltype(auto) {{\n"
            "        return openidl_object.{1}(static_cast<decltype(a)&&>(a)...); }}); return;\n",
            number, f.name);
    }
    out.proxies += std::format(
        "namespace {0} {{\n"
        "struct {1} final : {2} {{\n"
        "    ::openidl::Reference openidl_ref_;\n"
        "    {1}(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {{}}\n"
        "    {1}(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {{}}\n"
        "{3}}};\n"
        "}}\n",
        at.space, at.proxy, type, declared);
    out.adapters += std::format(
        "namespace {0} {{\n"
        "template <class Openidl_to> struct {1}_root : {2} {{\n"
        "    using earlier = Openidl_to;\n"
        "    std::shared_ptr<Openidl_to> openidl_to;\n"
        "    explicit {1}_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {{}}\n"
        "}};\n"
        "{3}"
        "template <class Openidl_to> using {1}_from = {4};\n"
        "}}\n",
        at.space, short_name, type, adapter, chain);
    out.definitions += defined;
    out.definitions += std::format(
        "void openidl::Interface<{0}>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,\n"
        "                                     ::openidl::Reader& in, ::openidl::Writer& out) {{\n"
        "    [[maybe_unused]] auto& openidl_object = *static_cast<{0}*>(object);\n"
        "    switch (function) {{\n{1}"
        "    default: ::openidl::no_function(\"{2}\", function);\n"
        "    }}\n}}\n",
        type, cases, as(of.name));
}

std::string value_of(const type& t, const renaming& as) {
    const std::string name = "::" + t.name;
    std::string members;
    for (const auto& member : t.members)
        members += (members.empty() ? "" : ", ") + (t.enumeration ? name + "::" + member : "&" + name + "::" + member);
    if (t.enumeration)
        return std::format(
            "template <> struct openidl::Enumeration<{0}> {{\n"
            "    static constexpr std::string_view name = \"{1}\";\n"
            "    static constexpr std::array<{0}, {2}> values{{ {3} }};\n"
            "    static constexpr std::array<std::string_view, {2}> names{{ {4} }};\n}};\n",
            name, as(t.name), t.members.size(), members, quoted_list(t.members));
    return std::format(
        "template <> struct openidl::Value<{0}> {{\n"
        "    static constexpr std::string_view name = \"{1}\";\n"
        "    static constexpr auto fields = std::tuple{{ {2} }};\n"
        "    static constexpr std::array<std::string_view, {3}> names{{ {4} }};\n}};\n",
        name, as(t.name), members, t.members.size(), quoted_list(t.members));
}

std::string functions_of(const interface& of, const renaming& as) {
    std::string list;
    std::size_t number = 0;
    for (const function& f : of.functions) {
        ++number;
        list += std::format("        ::openidl::Function<Proxy_::openidl_r{0}, Proxy_::openidl_f{0}>{{ \"{1}\", {2}, {3} }},\n",
                            number, f.name, f.constant, !f.pure);
    }
    return std::format(
        "template <> struct openidl::Functions<::{0}> {{\n"
        "    using Proxy_ = {1};\n"
        "    static constexpr std::string_view name = \"{3}\";\n"
        "    static constexpr auto list = std::tuple{{\n{2}    }};\n}};\n",
        of.name, proxy_of(of.name).qualified(), list, as(of.name));
}

std::string interface_of(const reading& read, const interface& of, const renaming& as) {
    const std::vector<std::string> blocks = ordered(read, of, as);
    std::vector<std::string> stated, names;
    for (const auto& name : blocks) stated.push_back(as(name));
    for (const auto& f : of.functions) names.push_back(f.name);
    std::ranges::sort(names);
    const bool forwards = std::ranges::adjacent_find(names) == names.end();
    std::string types, layout;
    for (const auto& name : blocks) types += (types.empty() ? "::" : ", ::") + name;
    for (const auto& name : blocks) {
        const auto value = std::ranges::find(read.types, name, &type::name);
        if (value == read.types.end()) {
            const auto other = std::ranges::find(read.interfaces, name, &interface::name);
            layout += std::format("        {}u,\n", other == read.interfaces.end() ? 0u : other->before_destructor);
        } else if (!value->enumeration) {
            layout += std::format("        static_cast<std::uint32_t>(sizeof(::{0})), static_cast<std::uint32_t>(alignof(::{0})),\n", name);
            for (const auto& field : value->members)
                layout += std::format("        static_cast<std::uint32_t>(__builtin_offsetof(::{}, {})),\n", name, field);
        }
    }
    return std::format(
        "template <> struct openidl::Interface<::{0}> {{\n"
        "    using Proxy = {1};\n"
        "    static constexpr const char* name = \"{6}\";\n"
        "    template <class Openidl_to> using From = {7}<Openidl_to>;\n"
        "    static constexpr bool forwards = {8};\n"
        "    static constexpr const char* description = ::openidl::description<{2}>.data();\n"
        "    static constexpr std::array<std::string_view, {3}> blocks{{ {4} }};\n"
        "    static constexpr std::uint32_t layout[] = {{\n{5}    }};\n"
        "    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,\n"
        "                         ::openidl::Writer& out);\n}};\n",
        of.name, proxy_of(of.name).qualified(), types, blocks.size(), quoted_list(stated), layout, as(of.name),
        "::" + proxy_of(of.name).space + "::" + last(of.name) + "_from", forwards);
}

// What is stated of an interface as members, whatever side holds them.
std::string members_of(const reading& read, const with_members& of) {
    std::string at, list, fields, description, widths;
    for (const member& m : of.members) {
        at += std::format("{}&::{}<Side>::{}", at.empty() ? "" : ", ", of.name, m.name);
        list += std::format("        {{ {}, {}, ::openidl::Pattern::{}, ::openidl::Effect::{}, {}, {} }},\n", literal(m.name), literal(m.summary), m.pattern,
                            m.effect, m.named, m.carried_out);
    }
    for (const member& m : of.members)
        widths += std::format("static_assert(::openidl::width_of<decltype(::{}<::openidl::Here>::{})>() == {}, \"openidl: an integer of {} has another width here "
                              "than in its description: state it, as std::int32_t does\");\n", of.name, m.name, m.width, m.name);
    // The summaries of the fields of what it reaches.
    std::size_t noted = 0;
    for (const field_note& note : read.notes)
        if (std::ranges::contains(of.description, "value " + note.value))
            ++noted, fields += std::format("        {{ {}, {}, {} }},\n", literal(note.value), literal(note.field), literal(note.summary));
    for (const std::string& line : of.description)
        if (!line.empty()) description += "\n        " + literal(line + "\n");
    return std::format(
        "template <class Side> struct openidl::Members<::{0}<Side>> {{\n"
        "    static constexpr std::string_view name = {1};\n"
        "    static constexpr std::uint32_t version = {2};\n"
        "    static constexpr auto at = std::tuple{{ {3} }};\n"
        "    static constexpr std::array<::openidl::Member, {4}> list{{{{\n{5}    }}}};\n"
        "    static constexpr std::array<::openidl::Field, {6}> fields{{{{\n{7}    }}}};\n"
        "    static constexpr std::string_view description ={8};\n}};\n{9}",
        of.name, literal(of.stated), of.version, at, of.members.size(), list, noted, fields, description, widths);
}

// The module of the interface. `path' is what its `#line' lines name the
// author's file, `own' what they name the generated file itself.
std::expected<std::string, std::vector<std::pair<unsigned, std::string>>>
module_text(const source& file, const module_facts& facts, const reading& read, std::string_view path, std::string_view own,
            const renaming& as) {
    composed parts;
    for (const auto& i : read.interfaces) proxy(parts, file, i, as);
    if (read.interfaces.empty() && read.as_members.empty())
        parts.refusals.emplace_back(facts.declaration_line, "no interface: a class with virtual functions (3.2), or a class template that is an openidl::interface (3.4)");
    if (!parts.refusals.empty()) return std::unexpected(parts.refusals);

    std::string out = facts.declared.substr(0, facts.after_declaration);
    out += "import std;\n";
    if (!read.interfaces.empty()) out += "import openidl;\n";
    if (!read.as_members.empty()) out += "import openidl.members;\n";
    out += std::format("#line {} \"{}\"\n", facts.declaration_line + 1, path);
    out += facts.declared.substr(facts.after_declaration);
    out += std::format("{}{}{}: what follows is generated from the declarations above; do not edit.\n", marker, version, as.note());
    out += std::format("#line {} \"{}\"\n", std::ranges::count(out, '\n') + 2, own);
    out += parts.proxies;
    out += parts.adapters;
    for (const auto& t : read.types) out += value_of(t, as);
    for (const auto& i : read.interfaces) out += functions_of(i, as);
    for (const auto& i : read.interfaces) out += interface_of(read, i, as);
    for (const auto& i : read.as_members) out += members_of(read, i);
    out += parts.definitions;
    return out;
}

// The author's text a generated module was made from, where it was made by this
// version of the generator.
std::optional<std::string> made_from(std::string_view generated, const renaming& as) {
    std::string text(generated);
    std::erase(text, '\r');
    const std::size_t end = text.rfind(std::format("{}{}{}: ", marker, version, as.note()));
    // `import std;', an import of each module of openidl's that is used, and the `#line' of the author's file.
    const std::size_t added = text.find("import std;\nimport openidl");
    if (end == std::string::npos || added == std::string::npos || added > end) return std::nullopt;
    std::size_t rest = added;
    while (!std::string_view(text).substr(rest).starts_with("#line ")) {
        rest = text.find('\n', rest) + 1;
        if (rest == 0 || rest > end) return std::nullopt;
    }
    rest = text.find('\n', rest) + 1;
    // `end' is the line end that the marker brings with it; the author's text ends before it.
    return with_notes(text.substr(0, added) + text.substr(rest, end - rest));
}

}  // namespace mcpp::openlifa::openidl_gen::detail
