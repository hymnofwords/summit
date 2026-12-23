#include <iostream>
#include "sevens.hpp"
// Walk n = 275 and ask for exactly one 7.
int main() {
    long long n = 275;
    int k = 1;
    Sevens s(n, k);
    int len = (int)s.limit.size(), used = 0;
    std::string prefix;
    long long total = 0;
    std::cout << "| Position | Tight prefix | Limit digit | Smaller digits free the rest | Numbers added | Running total |\n"
                 "|---:|---|---:|---|---:|---:|\n";
    for (int pos = 0; pos < len; ++pos) {
        long long here = 0;
        std::string parts;
        for (int d = 0; d < s.limit[pos]; ++d) {
            long long c = s.go(pos + 1, used + (d == 7), false);
            here += c;
        }
        long long plain = s.limit[pos] > 0 ? s.go(pos + 1, used, false) : 0;
        int sevens_here = s.limit[pos] > 7;
        int others = s.limit[pos] - sevens_here;
        if (others) parts = std::to_string(others) + " non-7 digits x " + std::to_string(plain);
        if (sevens_here) parts += " + digit 7 x " + std::to_string(s.go(pos + 1, used + 1, false));
        if (parts.empty()) parts = "none";
        total += here;
        std::cout << "| " << pos << " | " << (prefix.empty() ? "(empty)" : prefix) << " | " << s.limit[pos]
                  << " | " << parts << " | " << here << " | " << total << " |\n";
        used += s.limit[pos] == 7;
        prefix += char('0' + s.limit[pos]);
    }
    std::cout << "| end | " << prefix << " | | " << n << " itself has " << used << " seven(s) | " << (used == k) << " | "
              << total + (used == k) << " |\n";
    std::cout << "\n| Positions left | Sevens so far | Completions with exactly one 7 in total |\n|---:|---:|---:|\n";
    for (int pos = len - 1; pos >= 1; --pos)
        for (int u = 0; u <= 1; ++u) {
            int left = len - pos;
            std::cout << "| " << left << " | " << u << " | " << s.go(pos, u, false) << " |\n";
        }
    std::cout << "\nWhole call: count = " << Sevens(n, k).count() << ", contest version = " << count_sevens(n, k) << "\n";
}
