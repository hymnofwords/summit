#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<long long, long long>> s(n);
    for (auto& [a, b] : s) std::cin >> a >> b;
    long long now = 0;
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 1) std::cin >> now;
        else if (op == 2) {
            int i;
            std::cin >> i;
            std::cin >> s[i].first >> s[i].second;
        } else {
            int l, r;
            std::cin >> l >> r;
            long long best = s[l].first * now + s[l].second;
            for (int i = l; i <= r; ++i) best = std::max(best, s[i].first * now + s[i].second);
            std::cout << best << '\n';
        }
    }
}
