#include <iostream>
#include <utility>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<long long, long long>> f(static_cast<std::size_t>(n));
    for (auto& [a, b] : f) std::cin >> a >> b;
    while (q--) {
        int l, r;
        long long x;
        std::cin >> l >> r >> x;
        for (; l <= r; ++l) x = (f[static_cast<std::size_t>(l)].first * x + f[static_cast<std::size_t>(l)].second) % 998244353;
        std::cout << x << '\n';
    }
}
