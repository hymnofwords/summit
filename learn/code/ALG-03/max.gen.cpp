#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 10), top = (1LL << r.get(1, 8)) - 1;
    std::cout << n << ' ' << r.get(0, top) << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ';
    std::cout << '\n';
}
