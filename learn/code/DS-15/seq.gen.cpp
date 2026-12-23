#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 10), q = r.get(1, 30);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(-9, 9) << ' ';
    std::cout << '\n';
    for (int i = 0; i < q; ++i) {
        long long c = r.get(1, 5);
        if (c == 2 && n == 1) c = 1;
        if (c == 1) {
            std::cout << 1 << ' ' << r.get(0, n) << ' ' << r.get(-9, 9) << '\n';
            ++n;
        } else if (c == 2) {
            std::cout << 2 << ' ' << r.get(0, n - 1) << '\n';
            --n;
        } else {
            long long a = r.get(0, n - 1), b = r.get(a, n - 1);
            std::cout << c << ' ' << a << ' ' << b;
            if (c == 5) std::cout << ' ' << r.get(0, n - (b - a + 1));
            std::cout << '\n';
        }
    }
}
