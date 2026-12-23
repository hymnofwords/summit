#include <iostream>
#include "cycles.hpp"
// Input: n, then n flags: is loop length L allowed (L = 1..n).
int main() {
    int n;
    std::cin >> n;
    std::vector<int> allowed(n + 1, 0);
    for (int len = 1; len <= n; ++len) std::cin >> allowed[len];
    std::cout << allowed_functions(n, allowed) << '\n';
}
