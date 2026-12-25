// mcpp.openlifa.openidl_gen: the module of an openidl interface, generated from
// the declarations its author wrote (openidl SPEC.md, clause 8).
//
// An interface's package has the declarations and one line in its build.mcpp:
//
//     import mcpp;
//     import mcpp.openlifa.openidl_gen;
//     int main() { return mcpp::openlifa::openidl_gen::generate("idl/filter.cppm"); }
//
// A package carries what was generated beside the declarations
// (`idl/filter.gen.cppm'), and a build takes that file where it was made from
// this very text by this version of the generator: it needs no generator and no
// compiler that has reflection (openidl SPEC 8). Where there is no such file the
// declarations are read by the reflection of GCC 16, the index's, on Linux and
// on Windows. `OPENIDL_UPDATE=1' reads them even so and writes the file.
module;
#include <cstdlib>

export module mcpp.openlifa.openidl_gen;

import std;
import mcpp;
import :source;
import :compose;
import :reflect;

export namespace mcpp::openlifa::openidl_gen {

struct options {
    std::string source;        // the author's module interface unit, relative to the package root
    std::string carried = {};  // what the package carries; empty: `<name>.gen.cppm' beside the source
    // An earlier form of an interface, kept beside the current one (openidl SPEC 7): its declarations are in the
    // namespace `declared_in' and its description states their names as of `stated_as'.
    std::string declared_in = {}, stated_as = {};
};

// 0 when the module is part of the build (or a payload is being installed, after
// which the program runs again); 1 when the declarations are refused, with the
// reason reported. A build program returns it from `main'.
int generate(const options& asked);
inline int generate(std::string_view source) { return generate(options{ std::string(source) }); }

// What the generator refuses of the description in `source', a line each as
// `<line>: <what>'; empty where it takes it, and nothing while the compiler is
// being installed. For the generator's own tests.
std::optional<std::string> refusals(std::string_view source);

}  // namespace mcpp::openlifa::openidl_gen

module :private;

namespace mcpp::openlifa::openidl_gen {
namespace {

namespace fs = std::filesystem;
using namespace detail;
using refusal_list = std::vector<std::pair<unsigned, std::string>>;

std::optional<std::string> text_of(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) return std::nullopt;
    return std::string(std::istreambuf_iterator<char>(in), {});
}

// Written only where it changes, so what was compiled from it stays.
bool write(const fs::path& file, std::string_view text) {
    if (text_of(file) == text) return true;
    std::error_code ec;
    fs::create_directories(file.parent_path(), ec);
    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    out << text;
    return static_cast<bool>(out.flush());
}

bool windows_host() { return std::string_view(mcpp::host()).find("windows") != std::string_view::npos; }

std::string shell_quoted(std::string_view argument) {
    if (windows_host()) return "\"" + std::string(argument) + "\"";
    std::string out = "'";
    for (const char c : argument)
        if (c == '\'') out += "'\\''";
        else out += c;
    return out + "'";
}

std::string literal(std::string_view value) {
    std::string out = "\"";
    for (const char c : value) {
        if (c == '"' || c == '\\') out += '\\';
        out += c;
    }
    return out + "\"";
}

struct compiler {
    std::string program;
    std::vector<std::string> flags;
};

// The report of the reflecting program, or the compiler's own words where the
// declarations do not compile.
std::expected<std::string, std::string> reflect(const module_facts& facts, const std::string& named_as,
                                                const compiler& gxx, const fs::path& scratch) {
    const fs::path unit = scratch / "openidl-reflect.cpp";
    const fs::path said = scratch / "openidl-reflect.txt";
    std::string program(prelude);
    program += std::format("#line 1 {}\n", literal(named_as));
    program += facts.plain;
    program += std::format("#line 1 \"openidl-reflect\"\n#define OPENIDL_SOURCE {}\n", literal(named_as));
    program += reader;
    if (!write(unit, program)) return std::unexpected("cannot write " + unit.string());

    std::string command = shell_quoted(gxx.program) + " -std=c++26 -freflection -fsyntax-only -fmessage-length=0"
                          " -fdiagnostics-color=never -fdiagnostics-plain-output";
    for (const auto& flag : gxx.flags) command += " " + shell_quoted(flag);
    command += " " + shell_quoted(unit.string()) + " > " + shell_quoted(said.string()) + " 2>&1";
    if (windows_host()) command = "\"" + command + "\"";
    std::system(command.c_str());

    const std::string output = text_of(said).value_or("");
    constexpr std::string_view open = "openidl-report:";
    const std::size_t at = output.rfind(open);
    const std::size_t end = at == std::string::npos ? at : output.find(';', at + open.size());
    if (end == std::string::npos) return std::unexpected(output.empty() ? "no output of " + gxx.program : output);
    std::string report;
    const auto digit = [](char c) { return c <= '9' ? c - '0' : c - 'a' + 10; };
    for (std::size_t i = at + open.size(); i + 1 < end; i += 2)
        report += static_cast<char>(digit(output[i]) * 16 + digit(output[i + 1]));
    return report;
}

struct made {
    std::string module;       // the generated module, empty where refused
    refusal_list refused;
    std::string failed;       // the compiler's own words
};

// The module of the interface in `file'. `path' is what the generated text calls
// the author's file and `own' what it calls itself.
made generated(const source& file, const module_facts& facts, const compiler& gxx, const fs::path& scratch,
               std::string_view named_as, std::string_view path, std::string_view own, const renaming& as = {}) {
    made result;
    if (!facts.refusals.empty()) {
        result.refused = facts.refusals;
        return result;
    }
    const auto report = reflect(facts, std::string(named_as), gxx, scratch);
    if (!report) {
        result.failed = report.error();
        return result;
    }
    const reading read = records(*report);
    if (!read.refusals.empty()) {
        result.refused = read.refusals;
        return result;
    }
    auto text = module_text(file, facts, read, path, own, as);
    if (text) result.module = std::move(*text);
    else result.refused = text.error();
    return result;
}

void report_refusals(const std::string& path, const refusal_list& refused) {
    for (const auto& [line, what] : refused) std::println(std::cerr, "error: {}:{}: {}", path, line, what);
    std::cerr.flush();
}

// The compiler the index offers this host, asked for only now; empty while it is
// being installed.
std::optional<compiler> index_compiler() {
    if (windows_host()) {
        const std::string gcc = mcpp::xpkg_request("xim", "mingw-gcc");
        if (mcpp::xpkg_pending()) return std::nullopt;
        return compiler{ gcc.empty() ? "" : (fs::path(gcc) / "bin" / "g++.exe").string(), {} };
    }
    const std::string gcc = mcpp::xpkg_request("xim", "gcc");
    const std::string glibc = mcpp::xpkg_request("xim", "glibc");
    const std::string headers = mcpp::xpkg_request("xim", "linux-headers");
    if (mcpp::xpkg_pending()) return std::nullopt;
    if (gcc.empty() || glibc.empty() || headers.empty()) return compiler{};
    return compiler{ (fs::path(gcc) / "bin" / "g++").string(),
                     { "-idirafter", (fs::path(glibc) / "include").string(), "-idirafter", (fs::path(headers) / "include").string() } };
}

// Whether the index has a GCC 16 for the machine this build runs on.
bool has_reflection() {
    const std::string_view host = mcpp::host();
    if (host.find("linux") != std::string_view::npos) return host.find("musl") == std::string_view::npos;
    return host.find("windows") != std::string_view::npos && host.starts_with("x86_64");
}

// The generated text with the paths of this machine in its `#line' lines.
std::string placed(std::string text, std::string_view path, const fs::path& source, std::string_view own, const fs::path& file) {
    const auto replace = [&](std::string_view from, const fs::path& to) {
        const std::string line = " " + literal(from) + "\n";
        const std::size_t at = text.find(line, text.find("\n#line "));
        if (at != std::string::npos) text.replace(at, line.size(), " " + literal(to.generic_string()) + "\n");
    };
    replace(path, source);
    replace(own, file);
    return text;
}

}  // namespace

std::optional<std::string> refusals(std::string_view source_name) {
    const fs::path path = (fs::path(mcpp::manifest_dir()) / source_name).lexically_normal();
    mcpp::rerun_if_changed(path.generic_string().c_str());
    const auto read = text_of(path);
    if (!read) return "0: cannot read " + path.generic_string() + "\n";
    const source file = read_tokens(*read);
    const module_facts facts = module_of(file);
    compiler gxx;
    if (facts.refusals.empty()) {
        const auto found = index_compiler();
        if (!found) return std::nullopt;
        gxx = *found;
    }
    const fs::path scratch = fs::path(mcpp::out_dir()) / "openidl" / path.stem();
    const made result = generated(file, facts, gxx, scratch, path.generic_string(), source_name, "generated.cppm");
    std::string out;
    for (const auto& [line, what] : result.refused) out += std::format("{}: {}\n", line, what);
    if (!result.failed.empty()) out += "0: " + result.failed;
    return out;
}

int generate(const options& asked) {
    const fs::path root = mcpp::manifest_dir();
    const fs::path source_path = (root / asked.source).lexically_normal();
    const std::string path = fs::path(asked.source).generic_string();
    const fs::path carried_path = asked.carried.empty()
        ? source_path.parent_path() / (source_path.stem().string() + ".gen.cppm")
        : (root / asked.carried).lexically_normal();
    const std::string own = carried_path.lexically_relative(root).generic_string();
    const fs::path out = fs::path(mcpp::out_dir()) / "openidl";
    const fs::path out_file = out / source_path.filename();
    const auto set = [](const char* name) {
        const char* value = std::getenv(name);
        return value && *value && std::string_view(value) != "0";
    };
    const bool update = set("OPENIDL_UPDATE");
    mcpp::rerun_if_changed(source_path.generic_string().c_str());
    mcpp::rerun_if_changed(carried_path.generic_string().c_str());
    mcpp::rerun_if_env_changed("OPENIDL_UPDATE");

    const auto read = text_of(source_path);
    if (!read) {
        std::println(std::cerr, "error: openidl: no file {}", source_path.generic_string());
        return 1;
    }
    const source file = read_tokens(*read);
    const module_facts facts = module_of(file);
    if (!facts.refusals.empty()) {
        report_refusals(path, facts.refusals);
        return 1;
    }
    const auto carried = text_of(carried_path);
    const renaming as{ asked.declared_in, asked.stated_as };
    const bool current = carried && made_from(*carried, as) == file.text;
    const auto use = [&](const std::string& module) {
        if (!write(out_file, placed(module, path, source_path, own, out_file))) {
            std::println(std::cerr, "error: openidl: cannot write {}", out_file.generic_string());
            return 1;
        }
        mcpp::generated(out_file.generic_string().c_str());
        return 0;
    };

    if (current && (!update || !has_reflection())) {
        std::string module = *carried;
        std::erase(module, '\r');
        return use(module);
    }
    if (!has_reflection()) {
        std::println(std::cerr, "error: openidl: {} {} of {} by openidl-gen {}, and this system has no GCC 16 to read it",
                     own, carried ? "was not made from the text" : "is not there: nothing was made from the text", path, version);
        std::println(std::cerr, "       help: build the package once on Linux or Windows with OPENIDL_UPDATE=1 and keep {}", own);
        return 1;
    }

    const auto gxx = index_compiler();
    if (!gxx) return 0;  // the payload is being installed; this program runs again
    if (gxx->program.empty()) {
        std::println(std::cerr, "error: openidl: the index's GCC 16 is not installed");
        return 1;
    }
    const made result = generated(file, facts, *gxx, out, source_path.generic_string(), path, own, as);
    if (!result.failed.empty()) {
        std::println(std::cerr, "error: openidl: {} does not compile as a description:\n{}", path, result.failed);
        return 1;
    }
    if (result.module.empty()) {
        report_refusals(path, result.refused);
        return 1;
    }
    if (update) {
        if (!write(carried_path, result.module)) {
            std::println(std::cerr, "error: openidl: cannot write {}", carried_path.generic_string());
            return 1;
        }
    } else if (carried) {
        mcpp::warning(std::format("{} was not made from this text of {} by openidl-gen {}; a system without GCC 16 cannot "
                                  "build the package. Build once with OPENIDL_UPDATE=1 and keep the file", own, path, version).c_str());
    }
    return use(result.module);
}

}  // namespace mcpp::openlifa::openidl_gen
