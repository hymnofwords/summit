#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 70), q = r.get(1, 60), top = r.get(0, 1) ? 4 : 998244352;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ' << r.get(0, top) << '\n';
    while (q--) {
        int a = r.get(0, n - 1), b = r.get(0, n - 1);
        std::cout << std::min(a, b) << ' ' << std::max(a, b) << ' ' << r.get(0, top) << '\n';
    }
}
