#include <iostream>
#include "walls.hpp"
int main() {
    int n, s, e, lo, hi;
    std::cin >> n >> s >> e >> lo >> hi;
    std::cout << walks_between(Binom(n), n, s, e, lo, hi) << '\n';
}
