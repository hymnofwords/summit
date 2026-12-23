#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 5);
    std::cout << n << '\n';
    for (int s = 0; s < n; ++s) {
        int d = r.get(r.get(0, 7) == 0 ? 0 : 1, 3);
        std::cout << d;
        for (int i = 0; i < d; ++i) std::cout << ' ' << r.get(0, n - 1);
        std::cout << '\n';
    }
}
