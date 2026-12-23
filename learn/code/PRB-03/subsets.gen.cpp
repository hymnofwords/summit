#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 9), m = r.get(0, 1) ? r.get(1, 40) : r.get(100, 3000);
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, m - 1) << ' ';
    std::cout << '\n';
}
