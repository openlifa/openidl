// Clause 7: each pair of conformance/pairs/ gives the numbers in common, or the
// two lines that differ.
import std;
import openidl;

int main() {
    int failures = 0, pairs = 0;
    for (const auto& entry : std::filesystem::directory_iterator("conformance/pairs")) {
        std::ifstream file(entry.path());
        std::map<std::string, std::string> sections;
        std::string section;
        for (std::string line; std::getline(file, line);) {
            if (line.ends_with('\r')) line.pop_back();
            if (line.starts_with("--- ")) section = line.substr(4);
            else sections[section] += line + "\n";
        }
        const auto agreed = openidl::compare(sections["mine"], sections["theirs"]);
        std::string got;
        if (agreed) {
            for (const auto* side : { &agreed->mine, &agreed->theirs }) {
                std::string counts;
                for (const auto n : *side) counts += (counts.empty() ? "" : " ") + std::to_string(n);
                got += counts + "\n";
            }
        } else {
            got = agreed.error().mine + "\n" + agreed.error().theirs + "\n";
        }
        const std::string& wanted = sections[agreed ? "common" : "differ"];
        // A difference within a block names that block; only two descriptions of different interfaces have none.
        bool named = true;
        if (!agreed) {
            const std::string& block = agreed.error().block;
            const auto headed = [&](const char* kind) { return !block.empty() && sections["mine"].contains(kind + block); };
            named = block.empty() ? agreed.error().mine.starts_with("interface ") || agreed.error().mine.starts_with("members ")
                                  : headed("interface ") || headed("members ") || headed("value ") || headed("enum ");
        }
        ++pairs;
        if (got != wanted || !named) {
            ++failures;
            std::println("FAIL {}:\n{}", entry.path().filename().string(), got);
        }
    }
    std::println("pairs: {} read, {} failed", pairs, failures);
    return failures == 0 && pairs != 0 ? 0 : 1;
}
