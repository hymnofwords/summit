#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 8), q = r.get(1, 8), top = (1LL << r.get(1, 7)) - 1;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ';
    std::cout << '\n';
    for (int i = 0; i < q; ++i) std::cout << r.get(1, 40) << ' ' << r.get(0, top + 3) << '\n';
}
