#include <iostream>
#include <map>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(static_cast<std::size_t>(n));
    for (auto& x : a) std::cin >> x;
    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        if (type == 1) { a[static_cast<std::size_t>(x)] = y; continue; }
        std::map<int, long long> count;
        for (int i = x; i <= y; ++i) ++count[a[static_cast<std::size_t>(i)]];
        long long pairs = 0;
        for (auto [v, c] : count) pairs += c * (c - 1) / 2;
        std::cout << pairs << '\n';
    }
}
