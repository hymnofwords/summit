#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 20), q = r.get(1, 60), top = r.get(0, 1) ? 20 : 1000000000;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << (i + 1 < n ? ' ' : '\n');
    while (q--) {
        int type = r.get(1, 3), a = r.get(0, n - 1), b = r.get(0, n - 1);
        if (type == 2) std::cout << 2 << ' ' << a << ' ' << r.get(0, top) << '\n';
        else {
            std::cout << type << ' ' << std::min(a, b) << ' ' << std::max(a, b);
            if (type == 1) std::cout << ' ' << r.get(1, top);
            std::cout << '\n';
        }
    }
}
