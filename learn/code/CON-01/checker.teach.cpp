// CON-01.03 A small output checker, like the one a judge runs after your program.
// Input:
//   line 1: the mode: "exact", "tokens", "nocase" or "float EPS" (for example "float 1e-6")
//   then the number of lines of the author's answer, then those lines
//   then the number of lines your program printed, then those lines
// Output: "OK", or "WRONG" with the first place where the two differ.
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Reads a count, then that many whole lines.
std::vector<std::string> readBlock() {
    int count;
    std::cin >> count;
    std::string rest;
    std::getline(std::cin, rest);              // finish the line that held the count
    std::vector<std::string> lines(count);
    for (auto& line : lines) std::getline(std::cin, line);
    return lines;
}

// True if the token looks like a number: optional sign, digits with at most one dot, optional exponent.
bool looksLikeNumber(const std::string& t) {
    size_t i = 0, digits = 0;
    if (i < t.size() && (t[i] == '+' || t[i] == '-')) i++;
    while (i < t.size() && isdigit((unsigned char)t[i])) { i++; digits++; }
    if (i < t.size() && t[i] == '.') {
        i++;
        while (i < t.size() && isdigit((unsigned char)t[i])) { i++; digits++; }
    }
    if (digits == 0) return false;            // "." or "-" alone is not a number
    if (i < t.size() && (t[i] == 'e' || t[i] == 'E')) {
        i++;
        if (i < t.size() && (t[i] == '+' || t[i] == '-')) i++;
        size_t expDigits = 0;
        while (i < t.size() && isdigit((unsigned char)t[i])) { i++; expDigits++; }
        if (expDigits == 0) return false;
    }
    return i == t.size();                     // nothing may be left over
}

std::string lower(std::string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// [region same]
// Do two tokens count as equal in this mode?
bool sameToken(const std::string& want, const std::string& got, const std::string& mode, double eps) {
    if (mode == "nocase") return lower(want) == lower(got);
    if (mode == "float" && looksLikeNumber(want) && looksLikeNumber(got)) {
        double a = std::stod(want), b = std::stod(got);
        double scale = std::fabs(a) > 1.0 ? std::fabs(a) : 1.0;   // absolute error for small numbers, relative for big ones
        return std::fabs(a - b) <= eps * scale + 1e-15;
    }
    return want == got;
}
// [endregion]

int main() {
    std::string mode;
    double eps = 0;
    std::cin >> mode;
    if (mode == "float") std::cin >> eps;
    std::vector<std::string> want = readBlock(), got = readBlock();

    if (mode == "exact") {                     // every line must match, character by character
        size_t lines = want.size() > got.size() ? want.size() : got.size();
        for (size_t k = 0; k < lines; k++) {
            if (k >= want.size() || k >= got.size() || want[k] != got[k]) {
                std::cout << "WRONG: line " << k + 1 << " differs\n";
                return 0;
            }
        }
        std::cout << "OK\n";
        return 0;
    }

    // [region loop]
    // Every other mode compares tokens: words separated by any spaces or line breaks.
    std::string wantText, gotText;
    for (auto& line : want) wantText += line + "\n";
    for (auto& line : got) gotText += line + "\n";
    std::istringstream a(wantText), b(gotText);
    std::string x, y;
    for (int k = 1;; k++) {
        bool hasX = static_cast<bool>(a >> x), hasY = static_cast<bool>(b >> y);
        if (!hasX && !hasY) break;             // both ended together: everything matched
        if (!hasY) { std::cout << "WRONG: output ended early at token " << k << "\n"; return 0; }
        if (!hasX) { std::cout << "WRONG: extra output at token " << k << "\n"; return 0; }
        if (!sameToken(x, y, mode, eps)) {
            std::cout << "WRONG: token " << k << " expected " << x << " got " << y << "\n";
            return 0;
        }
    }
    std::cout << "OK\n";
    // [endregion]
    return 0;
}
