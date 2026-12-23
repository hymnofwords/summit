#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(0, 6);
    std::cout << n << '\n';
    for (int i = 0; i < (1 << n); ++i) std::cout << r.get(-9, 9) << ' ';
    std::cout << '\n';
}
