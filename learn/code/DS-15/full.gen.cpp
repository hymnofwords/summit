#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r.get(1, 40), n = 0;
    std::cout << q << '\n';
    for (int i = 0; i < q; ++i) {
        long long c = n == 0 ? 1 : r.get(1, 5);
        if (c == 1) {
            std::cout << "1 " << r.get(0, n) << ' ' << r.get(-9, 9) << '\n';
            ++n;
            continue;
        }
        long long a = r.get(0, n - 1), b = r.get(a, n - 1);
        if (c == 2) b = std::min(b, a + 1);
        std::cout << c << ' ' << a << ' ' << b;
        if (c == 4) std::cout << ' ' << r.get(-9, 9);
        std::cout << '\n';
        if (c == 2) n -= b - a + 1;
    }
}
