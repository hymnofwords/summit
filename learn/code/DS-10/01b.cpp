#include <algorithm>
#include <iostream>
#include <string>
int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    while (q--) {
        int type, l, r;
        std::cin >> type >> l;
        if (type == 1) { s[l] = s[l] == '1' ? '0' : '1'; continue; }
        std::cin >> r;
        int best = 0;
        for (int i = l; i <= r; ++i)
            for (int j = i; j <= r; ++j)
                if (std::count(s.begin() + i, s.begin() + j + 1, '1') == j - i + 1) best = std::max(best, j - i + 1);
        std::cout << best << '\n';
    }
}
