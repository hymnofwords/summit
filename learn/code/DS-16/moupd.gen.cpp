#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 9), q = r.get(1, 14), v = r.get(1, std::min(5, n + q));
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, v - 1) << ' ';
    std::cout << '\n';
    for (int i = 0; i < q; ++i) {
        if (r.get(0, 1)) std::cout << "1 " << r.get(0, n - 1) << ' ' << r.get(0, v - 1) << '\n';
        else {
            int x = r.get(0, n - 1), y = r.get(0, n - 1);
            std::cout << "2 " << std::min(x, y) << ' ' << std::max(x, y) << '\n';
        }
    }
}
