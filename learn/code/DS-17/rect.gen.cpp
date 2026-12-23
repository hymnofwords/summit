#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 7), m = r(1, 7), q = r(1, 30);
    std::cout << n << ' ' << m << ' ' << q << '\n';
    while (q--) {
        long long op = r(1, 2);
        auto [a, b] = r.range(0, n - 1);
        auto [c, d] = r.range(0, m - 1);
        std::cout << op << ' ' << a << ' ' << c << ' ' << b << ' ' << d;
        if (op == 1) std::cout << ' ' << r(-9, 9);
        std::cout << '\n';
    }
}
