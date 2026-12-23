#include <iostream>
#include "walls.hpp"
int main() {
    int n, hi;
    std::cin >> n >> hi;
    Binom choose(n);
    std::cout << (walks_between(choose, n, 0, 0, 0, hi) - walks_between(choose, n, 0, 0, 0, hi - 1) + MOD) % MOD << '\n';
}
