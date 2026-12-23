#include <iostream>
#include "cycles.hpp"
// Input: n, then count[1..n].
int main() {
    int n;
    std::cin >> n;
    std::vector<int> count(n + 1, 0);
    for (int len = 1; len <= n; ++len) std::cin >> count[len];
    std::cout << of_cycle_type(count) << '\n';
}
