#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = static_cast<int>(r.get(1, 7));
    std::cout << n << '\n';
    for (int i = 0; i < 2 * n; ++i) std::cout << r.get(-9, 9) << ' ';
    std::cout << '\n';
}
