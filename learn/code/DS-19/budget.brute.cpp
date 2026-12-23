#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    while (q--) {
        int l, r, got = 0;
        long long money;
        std::cin >> l >> r >> money;
        std::vector<long long> part(v.begin() + l, v.begin() + r + 1);
        std::sort(part.begin(), part.end());
        for (long long p : part) {
            if (p > money) break;
            money -= p;
            ++got;
        }
        std::cout << got << '\n';
    }
}
