#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 7);
    std::cout << n << ' ' << r.get(0, 20) << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(1, 5) << ' ' << r.get(1, 20) << '\n';
}
