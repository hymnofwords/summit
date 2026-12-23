#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 5), m = r.get(1, 5);
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) std::cout << r.get(-9, 9) << ' ';
        std::cout << '\n';
    }
}
