#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 7);
    std::cout << n << '\n';
    for (int row = 0; row < 2; ++row) {
        for (int i = 0; i < n; ++i) std::cout << (r.get(0, 3) != 0) << ' ';
        std::cout << '\n';
    }
}
