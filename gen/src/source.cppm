// An author's interface file as tokens: what it declares of itself (the module,
// its imports), and the text of a function's parameters.
module mcpp.openlifa.openidl_gen:source;

import std;

namespace mcpp::openlifa::openidl_gen::detail {

enum class kind { word, punctuation, literal, directive };

struct token {
    kind what;
    std::size_t begin, end;  // in the text
    unsigned line;
};

struct source {
    std::string text;  // with `\n' line ends, ending in one
    std::vector<token> tokens;

    [[nodiscard]] std::string_view of(const token& t) const { return std::string_view(text).substr(t.begin, t.end - t.begin); }
    [[nodiscard]] bool is(std::size_t at, std::string_view word) const { return at < tokens.size() && of(tokens[at]) == word; }
};

// Comments are left out; a preprocessor directive is one token.
source read_tokens(std::string text) {
    std::erase(text, '\r');
    if (!text.ends_with('\n')) text += '\n';
    source result{ std::move(text), {} };
    const std::string_view s = result.text;
    const auto word = [](char c) { return c == '_' || std::isalnum(static_cast<unsigned char>(c)) != 0 || static_cast<unsigned char>(c) >= 0x80; };
    unsigned line = 1;
    bool line_start = true;
    for (std::size_t i = 0; i < s.size();) {
        const char c = s[i];
        const std::size_t begin = i;
        const unsigned at = line;
        if (c == '\n') { ++line; ++i; line_start = true; continue; }
        if (c == ' ' || c == '\t' || c == '\f' || c == '\v') { ++i; continue; }
        if (s.substr(i).starts_with("//")) { i = std::min(s.find('\n', i), s.size()); continue; }
        if (s.substr(i).starts_with("/*")) {
            const std::size_t end = std::min(s.find("*/", i + 2), s.size() - 2) + 2;
            line += static_cast<unsigned>(std::ranges::count(s.substr(i, end - i), '\n'));
            i = end;
            continue;
        }
        if (c == '#' && line_start) {
            while (i < s.size() && !(s[i] == '\n' && s[i - 1] != '\\')) {
                if (s[i] == '\n') ++line;
                ++i;
            }
            result.tokens.push_back({ kind::directive, begin, i, at });
            continue;
        }
        line_start = false;
        kind what = kind::punctuation;
        if (word(c)) {
            what = kind::word;
            while (i < s.size() && (word(s[i]) || (s[i] == '\'' && std::isdigit(static_cast<unsigned char>(c))))) ++i;
            // A raw string: R"tag( ... )tag", with its prefix.
            if (i < s.size() && s[i] == '"' && s.substr(begin, i - begin).ends_with('R')) {
                const std::size_t open = s.find('(', i);
                if (open != std::string_view::npos) {
                    const std::string close = ")" + std::string(s.substr(i + 1, open - i - 1)) + "\"";
                    i = std::min(s.find(close, open), s.size() - close.size()) + close.size();
                    line += static_cast<unsigned>(std::ranges::count(s.substr(begin, i - begin), '\n'));
                    what = kind::literal;
                }
            }
        } else if (c == '"' || c == '\'') {
            what = kind::literal;
            for (++i; i < s.size() && s[i] != c && s[i] != '\n'; ++i)
                if (s[i] == '\\') ++i;
            ++i;
        } else if (s.substr(i).starts_with("::")) {
            i += 2;
        } else {
            ++i;
        }
        result.tokens.push_back({ what, begin, std::min(i, s.size()), at });
    }
    return result;
}

struct module_facts {
    std::string name;
    std::size_t after_declaration = 0;  // the offset of the line after `export module name;'
    unsigned declaration_line = 0;
    std::string plain;                  // the text a compiler that reads no modules is given
    std::string declared;               // the text a compiler that reads no annotations is given: each note a comment
    std::vector<std::pair<unsigned, std::string>> refusals;
};

// The text as a literal of C++.
std::string literal(std::string_view value) {
    std::string out = "\"";
    for (const char c : value) {
        if (c == '"' || c == '\\') out += '\\';
        if (c == '\n') out += "\\n";
        else out += c;
    }
    return out + "\"";
}

// The notes of an interface as members, `[[=...]]', as comments: the lines stay where they are, and `with_notes' has the
// author's text again.
constexpr std::string_view note_begins = "[[=", note_ends = "]]";
std::string without_notes(const source& file, std::vector<std::pair<unsigned, std::string>>& refusals) {
    std::string out;
    std::size_t done = 0;
    const auto& tokens = file.tokens;
    const auto adjacent = [&](std::size_t i, std::string_view first, std::string_view second) {
        return file.is(i, first) && file.is(i + 1, second) && tokens[i].end == tokens[i + 1].begin;
    };
    for (std::size_t i = 0; i + 2 < tokens.size(); ++i) {
        if (!adjacent(i, "[", "[") || !adjacent(i + 1, "[", "=")) continue;
        std::size_t end = i + 2;
        for (int open = 2; end < tokens.size() && open != 0; ++end) {
            if (file.is(end, "[")) ++open;
            else if (file.is(end, "]")) --open;
        }
        const std::string_view note = std::string_view(file.text).substr(tokens[i].begin, tokens[end - 1].end - tokens[i].begin);
        if (!note.ends_with(note_ends)) refusals.emplace_back(tokens[i].line, "a note ends in `]]' (3.4)");
        if (note.contains("*/")) refusals.emplace_back(tokens[i].line, "a note has no `*/' in it (3.4)");
        out += std::string_view(file.text).substr(done, tokens[i].begin - done);
        out += "/*", out += note, out += "*/";
        done = tokens[end - 1].end;
        i = end - 1;
    }
    return out += std::string_view(file.text).substr(done);
}
std::string with_notes(std::string text) {
    const std::string begins = "/*" + std::string(note_begins), ends = std::string(note_ends) + "*/";
    for (std::size_t at = 0; (at = text.find(begins, at)) != std::string::npos;) {
        const std::size_t end = text.find(ends, at);
        if (end == std::string::npos) break;
        text.erase(end + note_ends.size(), 2);
        text.erase(at, 2);
        at = end;
    }
    return text;
}

// What the file says of itself, and the same text with no module in it: the
// declarations of a module, its imports and `export' are blanked.
module_facts module_of(const source& file) {
    module_facts facts;
    facts.plain = file.text;
    facts.declared = without_notes(file, facts.refusals);
    if (with_notes(facts.declared) != file.text) facts.refusals.emplace_back(1, "a comment that reads `/*[[=' stands for a note, and nothing else begins so (3.4)");
    const auto blank = [&](std::size_t from, std::size_t to) {
        for (std::size_t i = from; i < to; ++i)
            if (facts.plain[i] != '\n') facts.plain[i] = ' ';
    };
    const auto& tokens = file.tokens;
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const token& t = tokens[i];
        if (t.what == kind::directive) {
            std::string_view directive = file.of(t).substr(1);
            directive.remove_prefix(std::min(directive.find_first_not_of(" \t"), directive.size()));
            if (directive.starts_with("if") || directive.starts_with("elif"))
                facts.refusals.emplace_back(t.line, "a description has no conditional part: it is the same interface on every system");
            continue;
        }
        const bool statement_start = i == 0 || file.is(i - 1, ";") || file.is(i - 1, "}") || tokens[i - 1].what == kind::directive
                                     || file.is(i - 1, "export");
        if (statement_start && (file.of(t) == "module" || file.of(t) == "import")) {
            std::size_t end = i + 1;
            std::string name;
            while (end < tokens.size() && !file.is(end, ";")) name += file.of(tokens[end++]);
            if (end == tokens.size()) continue;
            if (file.of(t) == "import") {
                if (name != "std" && name != "openidl" && name != "openidl.members")
                    facts.refusals.emplace_back(t.line, "a description imports std alone, openidl for a buffer and openidl.members for an interface as "
                                                        "members: `import " + name + "' (3.2)");
            } else if (!name.empty() && name != ":private") {
                if (name.find(':') != std::string::npos)
                    facts.refusals.emplace_back(t.line, "a description is a module interface unit, not a partition");
                if (i == 0 || !file.is(i - 1, "export"))
                    facts.refusals.emplace_back(t.line, "a description is a module interface unit: `export module " + name + ";'");
                facts.name = name;
                facts.declaration_line = tokens[end].line;
                facts.after_declaration = std::min(file.text.find('\n', tokens[end].begin), file.text.size() - 1) + 1;
            }
            blank(t.begin, tokens[end].end);
            i = end;
            continue;
        }
        if (file.of(t) == "export") blank(t.begin, t.end);
    }
    if (facts.name.empty()) facts.refusals.emplace_back(1, "no `export module <name>;': a description is a module interface unit");
    return facts;
}

// The parameters of the function `name' declared at `line' and `column', each as
// it is written without its default argument.
std::optional<std::vector<std::string>> parameters_at(const source& file, std::string_view name, unsigned line, unsigned column) {
    std::optional<std::size_t> found;
    std::size_t line_begin = 0;
    for (unsigned at = 1; at < line; ++at) line_begin = file.text.find('\n', line_begin) + 1;
    const std::size_t wanted = line_begin + (column > 0 ? column - 1 : 0);
    // The one of this name that is nearest before or at the place the compiler names.
    for (std::size_t i = 0; i + 1 < file.tokens.size(); ++i) {
        if (file.of(file.tokens[i]) != name || !file.is(i + 1, "(")) continue;
        if (file.tokens[i].line < line) continue;
        if (!found || file.tokens[i].begin <= wanted) found = i;
        if (file.tokens[i].begin >= wanted) break;
    }
    if (!found) return std::nullopt;

    std::vector<std::string> parameters;
    int brackets = 0, angles = 0;
    std::size_t first = *found + 2, last = first;  // tokens of the parameter being read: [first, last)
    bool defaulted = false;
    const auto take = [&] {
        if (last > first)
            parameters.push_back(file.text.substr(file.tokens[first].begin, file.tokens[last - 1].end - file.tokens[first].begin));
    };
    for (std::size_t i = *found + 2; i < file.tokens.size(); ++i) {
        const std::string_view t = file.of(file.tokens[i]);
        if (brackets == 0 && t == ")") {
            take();
            if (parameters.size() == 1 && parameters.front() == "void") parameters.clear();
            return parameters;
        }
        if (brackets == 0 && angles == 0 && t == ",") {
            take();
            first = last = i + 1;
            defaulted = false;
            continue;
        }
        if (t == "(" || t == "[" || t == "{") ++brackets;
        else if (t == ")" || t == "]" || t == "}") --brackets;
        else if (!defaulted && t == "<") ++angles;
        else if (!defaulted && t == ">") --angles;
        else if (brackets == 0 && angles == 0 && t == "=") defaulted = true;
        if (!defaulted) last = i + 1;
    }
    return std::nullopt;
}

}  // namespace mcpp::openlifa::openidl_gen::detail
