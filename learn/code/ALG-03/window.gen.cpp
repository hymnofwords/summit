#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 9), q = r.get(1, 8), top = (1LL << r.get(1, 7)) - 1;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ';
    std::cout << '\n';
    for (int i = 0; i < q; ++i) {
        long long a = r.get(1, n), b = r.get(1, n);
        std::cout << (a < b ? a : b) << ' ' << (a < b ? b : a) << '\n';
    }
}
