#include <chrono>
#include <iostream>
#include "select.hpp"
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    std::mt19937 rng(static_cast<std::uint32_t>(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::cout << kth_smallest(a, k, rng) << '\n';
}
