#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    std::vector<std::pair<int, int>> v;
    while (q--) {
        int c, lo, hi;
        std::cin >> c >> lo >> hi;
        if (c == 1) v.emplace_back(lo, hi);
        else if (c == 2) {
            auto it = std::find(v.begin(), v.end(), std::pair{lo, hi});
            std::cout << (it != v.end()) << '\n';
            if (it != v.end()) v.erase(it);
        } else {
            std::vector<std::pair<int, int>> out;
            for (auto [a, b] : v)
                if (std::max(a, lo) <= std::min(b, hi)) out.emplace_back(a, b);
            std::sort(out.begin(), out.end());
            if (c == 3) std::cout << !out.empty() << '\n';
            else {
                std::cout << out.size();
                for (auto [a, b] : out) std::cout << ' ' << a << ' ' << b;
                std::cout << '\n';
            }
        }
    }
}
