#include <chrono>
#include <iostream>
#include "universal.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::uint32_t> keys(n);
    for (auto& x : keys) std::cin >> x;
    std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    PerfectSet set(keys, rng);
    while (q--) {
        std::uint32_t x;
        std::cin >> x;
        std::cout << (set.contains(x) ? 1 : 0) << '\n';
    }
}
