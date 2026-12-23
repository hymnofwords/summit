#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<long long, long long>> f(static_cast<std::size_t>(n));
    for (auto& [a, b] : f) std::cin >> a >> b;
    while (q--) {
        int type, l;
        std::cin >> type >> l;
        if (type == 3) { std::cin >> f[static_cast<std::size_t>(l)].first >> f[static_cast<std::size_t>(l)].second; continue; }
        int r;
        std::cin >> r;
        if (type == 1) std::reverse(f.begin() + l, f.begin() + r + 1);
        else if (type == 2) {
            int p;
            std::cin >> p;
            std::vector<std::pair<long long, long long>> cut(f.begin() + l, f.begin() + r + 1);
            f.erase(f.begin() + l, f.begin() + r + 1);
            f.insert(f.begin() + p, cut.begin(), cut.end());
        } else {
            long long x;
            std::cin >> x;
            for (int i = l; i <= r; ++i) x = (f[static_cast<std::size_t>(i)].first * x + f[static_cast<std::size_t>(i)].second) % 998244353;
            std::cout << x << '\n';
        }
    }
}
