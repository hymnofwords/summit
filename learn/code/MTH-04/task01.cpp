#include <iostream>
#include "trade.hpp"
int main() {
    int n, k;
    long long m;
    std::cin >> n >> k >> m;
    std::vector<long long> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    std::cout << (can_trade(a, b, k, m) ? "YES" : "NO") << '\n';
}
