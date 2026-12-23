#include <iostream>
#include <string>
#include "str3.hpp"
int main() {
    const std::string s = "abaaba";
    const int m = 2 * static_cast<int>(s.size()) + 1;
    std::string t(m, '#');
    for (std::size_t i = 0; i < s.size(); ++i) t[2 * i + 1] = s[i];
    std::vector<int> p(m, 0);
    std::cout << "| i | Symbol | Window before [l, r] | Mirror | Free start | Extra steps | p[i] |\n|---|---|---|---|---|---|---|\n";
    for (int i = 0, l = 0, r = -1; i < m; ++i) {
        std::string window = r < 0 ? "none" : "[" + std::to_string(l) + ", " + std::to_string(r) + "]", mirror = "–";
        if (i <= r) {
            p[i] = std::min(r - i, p[l + r - i]);
            mirror = std::to_string(l + r - i);
        }
        int start = p[i];
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < m && t[i - p[i] - 1] == t[i + p[i] + 1]) ++p[i];
        std::cout << "| " << i << " | " << t[i] << " | " << window << " | " << mirror << " | " << start << " | " << p[i] - start << " | " << p[i] << " |\n";
        if (i + p[i] > r) {
            l = i - p[i];
            r = i + p[i];
        }
    }
    std::cout << (p == manacher(s) ? "" : "MISMATCH\n");
}
