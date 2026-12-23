#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long k = r.get(1, 7), m = r.get(1, 6);
    std::cout << k << ' ' << m << '\n';
    for (int i = 0; i < k; ++i) std::cout << r.get(0, (1 << (m + 1)) - 1) << ' ';
    std::cout << '\n';
}
