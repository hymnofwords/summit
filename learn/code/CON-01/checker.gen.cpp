// Random checker case: an answer made of words, integers and decimals, and a "program output"
// that is either a copy with harmless whitespace changes or a copy with one change that may matter.
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>
std::mt19937 rng;
int pick(int n) { return (int)(rng() % (unsigned)n); }
std::string randomToken() {
    const char* words[] = {"YES", "NO", "Yes", "no", "Case", "#1:", "Impossible", "-", "."};
    char buf[64];
    switch (pick(4)) {
        case 0: return words[pick(9)];
        case 1: std::snprintf(buf, sizeof buf, "%d", pick(2001) - 1000); return buf;
        case 2: std::snprintf(buf, sizeof buf, "%.*f", pick(7), (pick(2000001) - 1000000) / 997.0); return buf;
        default: std::snprintf(buf, sizeof buf, "%de%d", pick(10), pick(4)); return buf;
    }
}
std::string nudge(const std::string& t) {           // a small change: case, digits, extra decimals
    std::string s = t;
    switch (pick(4)) {
        case 0: for (char& c : s) c = (char)(pick(2) ? toupper((unsigned char)c) : tolower((unsigned char)c)); return s;
        case 1: if (!s.empty() && isdigit((unsigned char)s.back())) s.back() = (char)('0' + (s.back() - '0' + 1) % 10); return s;
        case 2: return s + (s.find('.') != std::string::npos ? "0000001" : "");
        default: return randomToken();
    }
}
int main(int, char** argv) {
    rng.seed(std::strtoul(argv[1], nullptr, 10));
    const char* modes[] = {"exact", "tokens", "nocase", "float 1e-6", "float 1e-3"};
    std::printf("%s\n", modes[pick(5)]);
    std::vector<std::vector<std::string>> want(1 + pick(3));
    for (auto& line : want) { line.resize(1 + pick(4)); for (auto& t : line) t = randomToken(); }
    std::vector<std::vector<std::string>> got = want;
    int change = pick(6);
    if (change == 1) { auto& line = got[pick((int)got.size())]; auto& t = line[pick((int)line.size())]; t = nudge(t); }
    if (change == 2) got.back().push_back(randomToken());
    if (change == 3) { got.back().pop_back(); if (got.back().empty()) got.pop_back(); if (got.empty()) got.push_back({}); }
    if (change == 4) got.push_back({});                // an extra blank line
    std::vector<std::string> printed;
    for (auto& line : got) {
        std::string s;
        for (size_t i = 0; i < line.size(); i++) s += (i ? std::string(1 + pick(2), ' ') : "") + line[i];
        if (change == 5 && pick(2)) s += " ";         // a trailing space
        printed.push_back(s);
    }
    if (change == 5 && printed.size() > 1 && pick(2)) { printed[0] += " " + printed[1]; printed.erase(printed.begin() + 1); }
    std::printf("%zu\n", want.size());
    for (auto& line : want) { for (size_t i = 0; i < line.size(); i++) std::printf("%s%s", i ? " " : "", line[i].c_str()); std::printf("\n"); }
    std::printf("%zu\n", printed.size());
    for (auto& s : printed) std::printf("%s\n", s.c_str());
}
