// Two descriptions of an interface: what they have in common, or the lines that differ (SPEC.md, clause 7).
// One side compares and tells the other the counts, so what a plugin links has none of this.
module openidl;

import std;

namespace openidl {
namespace {

struct Block {
    std::string_view header, kind, name;
    std::vector<std::string_view> lines;  // without their indentation
};

std::vector<Block> blocks_of(std::string_view text) {
    std::vector<Block> blocks;
    while (!text.empty()) {
        const std::size_t end = std::min(text.find('\n'), text.size());
        std::string_view line = text.substr(0, end);
        text.remove_prefix(std::min(end + 1, text.size()));
        if (line.starts_with("  ")) {
            if (!blocks.empty()) blocks.back().lines.push_back(line.substr(2));
            continue;
        }
        const std::size_t space = std::min(line.find(' '), line.size());
        std::string_view name = line.substr(std::min(space + 1, line.size()));
        name = name.substr(0, name.find(' '));
        blocks.push_back({ line, line.substr(0, space), name, {} });
    }
    return blocks;
}

// What the end of a line says and no comparison reads: a function's default, and what using a member does.
std::string_view without_default(std::string_view line, bool member) {
    if (line.ends_with(" {}")) line.remove_suffix(3);
    if (member)
        for (const std::string_view word : { " carried out", " personal", " external", " irreversible", " reversible" })
            if (line.ends_with(word)) line.remove_suffix(word.size());
    return line;
}

const Block* block_named(const std::vector<Block>& blocks, std::string_view name) {
    const auto found = std::ranges::find(blocks, name, &Block::name);
    return found == blocks.end() ? nullptr : &*found;
}

// A type that the line names and one side alone has a block of.
bool names_one_sided(std::string_view line, const std::vector<Block>& mine, const std::vector<Block>& theirs) {
    const auto in_name = [](char c) {
        return c == '_' || c == ':' || std::isalnum(static_cast<unsigned char>(c)) != 0;
    };
    for (std::size_t at = 0; at < line.size();) {
        std::size_t end = at;
        while (end < line.size() && in_name(line[end])) ++end;
        const std::string_view word = line.substr(at, end - at);
        if (!word.empty() && (block_named(mine, word) != nullptr) != (block_named(theirs, word) != nullptr)) return true;
        at = end + 1;
    }
    return false;
}

// The first pair of lines of two blocks of one name that do not agree.
std::optional<Difference> differ(const Block& mine, const Block& theirs, const std::vector<Block>& all_mine,
                                 const std::vector<Block>& all_theirs) {
    const bool members = mine.kind == "members";
    if (mine.kind != theirs.kind || ((mine.kind == "enum" || members) && mine.header != theirs.header))
        return Difference{ std::string(mine.header), std::string(theirs.header) };
    const std::size_t n = std::min(mine.lines.size(), theirs.lines.size());
    for (std::size_t i = 0; i < n; ++i) {
        if (without_default(mine.lines[i], members) != without_default(theirs.lines[i], members)
            || names_one_sided(mine.lines[i], all_mine, all_theirs))
            return Difference{ std::string(mine.lines[i]), std::string(theirs.lines[i]) };
    }
    // Values and enumerations of an interface as members do not grow: its bytes say nothing of what was added.
    if (all_mine.front().kind == "members" && !members && mine.lines.size() != theirs.lines.size())
        return Difference{ mine.lines.size() > n ? std::string(mine.lines[n]) : std::string(), theirs.lines.size() > n ? std::string(theirs.lines[n]) : std::string() };
    if (mine.kind != "interface") return std::nullopt;
    // A function one side alone has needs a default.
    for (std::size_t i = n; i < mine.lines.size(); ++i)
        if (!mine.lines[i].ends_with(" {}")) return Difference{ std::string(mine.lines[i]), {} };
    for (std::size_t i = n; i < theirs.lines.size(); ++i)
        if (!theirs.lines[i].ends_with(" {}")) return Difference{ {}, std::string(theirs.lines[i]) };
    return std::nullopt;
}

std::uint32_t shared_lines(const Block& block, const std::vector<Block>& other) {
    const Block* found = block_named(other, block.name);
    return found ? static_cast<std::uint32_t>(std::min(block.lines.size(), found->lines.size())) : 0;
}

}  // namespace

std::expected<Agreement, Difference> compare(std::string_view mine, std::string_view theirs) {
    if (mine == theirs) return Agreement{};
    const auto a = blocks_of(mine);
    const auto b = blocks_of(theirs);
    if (a.empty() || b.empty() || a.front().header != b.front().header)
        return std::unexpected(Difference{ a.empty() ? std::string() : std::string(a.front().header),
                                           b.empty() ? std::string() : std::string(b.front().header) });
    Agreement agreement;
    for (const Block& block : a) {
        if (const Block* other = block_named(b, block.name))
            if (auto difference = differ(block, *other, a, b)) {
                difference->block = block.name;
                return std::unexpected(std::move(*difference));
            }
        agreement.mine.push_back(shared_lines(block, b));
    }
    for (const Block& block : b) agreement.theirs.push_back(shared_lines(block, a));
    return agreement;
}

}  // namespace openidl
