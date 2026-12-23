#include <iostream>
#include "pairs.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    auto [lo, hi] = pairing_range(a, b);
    std::cout << lo << ' ' << hi << '\n';
}
