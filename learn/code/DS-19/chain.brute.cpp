#include <iostream>
#include <utility>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<long long, long long>> f(static_cast<std::size_t>(n));
    for (auto& [a, b] : f) std::cin >> a >> b;
    while (q--) {
        int type, i;
        std::cin >> type >> i;
        if (type == 1) { std::cin >> f[static_cast<std::size_t>(i)].first >> f[static_cast<std::size_t>(i)].second; continue; }
        int r;
        long long x;
        std::cin >> r >> x;
        for (; i <= r; ++i) x = (f[static_cast<std::size_t>(i)].first * x + f[static_cast<std::size_t>(i)].second) % 998244353;
        std::cout << x << '\n';
    }
}
