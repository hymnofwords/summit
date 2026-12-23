#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 12), top = r.get(0, 3);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ';
    std::cout << '\n';
}
