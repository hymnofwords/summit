#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(2, 12);
    std::cout << n << '\n';
    for (int i = 0; i < n - 2; ++i) std::cout << r.get(1, n) << ' ';
    std::cout << '\n';
}
