#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s = "aabxaabxcaab";
    const int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    z[0] = n;
    std::cout << "| i | letter | box [l, r) before | copied for free | letters compared | z[i] | box after |\n|---|---|---|---|---|---|---|\n";
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        std::string before = "[" + std::to_string(l) + ", " + std::to_string(r) + ")";
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        int copied = z[i], compared = 0;
        while (i + z[i] < n) {
            ++compared;
            if (s[z[i]] != s[i + z[i]]) break;
            ++z[i];
        }
        if (i + z[i] > r) { l = i; r = i + z[i]; }
        std::cout << "| " << i << " | " << s[i] << " | " << before << " | " << copied << " | " << compared
                  << " | " << z[i] << " | [" << l << ", " << r << ") |\n";
    }
}
