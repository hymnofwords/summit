// Prints the checker table for CON-01.03: several printed outputs against the author's answer,
// judged in four checker modes. The rules are the same as in checker.teach.cpp.
#include <cmath>
#include <cstdio>
#include <sstream>
#include <string>
#include <vector>

bool looksLikeNumber(const std::string& t) {
    size_t i = 0, digits = 0;
    if (i < t.size() && (t[i] == '+' || t[i] == '-')) i++;
    while (i < t.size() && isdigit((unsigned char)t[i])) { i++; digits++; }
    if (i < t.size() && t[i] == '.') { i++; while (i < t.size() && isdigit((unsigned char)t[i])) { i++; digits++; } }
    if (digits == 0) return false;
    if (i < t.size() && (t[i] == 'e' || t[i] == 'E')) {
        i++;
        if (i < t.size() && (t[i] == '+' || t[i] == '-')) i++;
        size_t e = 0;
        while (i < t.size() && isdigit((unsigned char)t[i])) { i++; e++; }
        if (e == 0) return false;
    }
    return i == t.size();
}
std::string lower(std::string s) { for (char& c : s) c = (char)tolower((unsigned char)c); return s; }
std::vector<std::string> split(const std::string& s, bool lines) {
    std::vector<std::string> r;
    if (lines) { std::string cur; for (char c : s) { if (c == '\n') { r.push_back(cur); cur.clear(); } else cur += c; } if (!cur.empty()) r.push_back(cur); return r; }
    std::istringstream in(s); std::string w; while (in >> w) r.push_back(w); return r;
}
bool judge(const std::string& want, const std::string& got, const std::string& mode) {
    if (mode == "exact") return split(want, true) == split(got, true);
    auto a = split(want, false), b = split(got, false);
    if (a.size() != b.size()) return false;
    for (size_t k = 0; k < a.size(); k++) {
        bool same;
        if (mode == "nocase") same = lower(a[k]) == lower(b[k]);
        else if (mode == "float" && looksLikeNumber(a[k]) && looksLikeNumber(b[k])) {
            double x = std::stod(a[k]), y = std::stod(b[k]);
            same = std::fabs(x - y) <= 1e-6 * std::fmax(1.0, std::fabs(x)) + 1e-15;
        } else same = a[k] == b[k];
        if (!same) return false;
    }
    return true;
}
std::string show(const std::string& s) {      // makes spaces and line breaks visible in a table cell
    std::string r = "`";
    for (char c : s) r += c == '\n' ? std::string("⏎") : c == ' ' ? std::string("␣") : std::string(1, c);
    return r + "`";
}

int main() {
    struct Case { std::string want, got, note; };
    std::vector<Case> cases = {
        {"20\n", "20\n", "same text"},
        {"20\n", "Enter n: Total: 20\n", "a friendly prompt"},
        {"3 5 8\n", "3  5\n8\n", "different spacing"},
        {"3 5 8\n", "3 5 8 \n", "a space at the end of the line"},
        {"Case #1: 3\n\nCase #2: 12\n", "Case #1: 3\n\nCase #2: 12\n\n", "an extra blank line at the end"},
        {"YES\n", "yes\n", "lower-case answer"},
        {"0.333333\n", "0.3333333333\n", "more decimals"},
        {"0.333333\n", "0.33\n", "too few decimals"},
        {"1000000\n", "1e+06\n", "scientific notation"},
        {"2.50\n", "2.5\n", "no trailing zero"},
    };
    std::printf("| Author's answer | Program printed | What changed | exact | tokens | nocase | float 1e-6 |\n|---|---|---|---|---|---|---|\n");
    for (auto& c : cases) {
        std::printf("| %s | %s | %s |", show(c.want).c_str(), show(c.got).c_str(), c.note.c_str());
        for (const char* m : {"exact", "tokens", "nocase", "float"}) std::printf(" %s |", judge(c.want, c.got, m) ? "OK" : "**wrong**");
        std::printf("\n");
    }
    std::printf("\n`␣` marks a space and `⏎` a line break.\n");
    return 0;
}
