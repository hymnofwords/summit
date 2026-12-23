#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 7), m = r(1, 7), q = r(1, 30);
    std::cout << n << ' ' << m << ' ' << q << '\n';
    while (q--) {
        if (r(0, 1)) std::cout << 1 << ' ' << r(0, n - 1) << ' ' << r(0, m - 1) << ' ' << r(-9, 9) << '\n';
        else {
            auto [a, b] = r.range(0, n - 1);
            auto [c, d] = r.range(0, m - 1);
            std::cout << 2 << ' ' << a << ' ' << c << ' ' << b << ' ' << d << '\n';
        }
    }
}
