#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 10), q = r(1, 30), top = r(0, 3) == 0 ? 1000000000 : 8;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r(0, top) << ' ';
    std::cout << '\n';
    while (q--) {
        long long op = r(0, 2) == 0 ? 1 : r(4, 5);
        auto [a, b] = r.range(0, n - 1);
        std::cout << op << ' ' << a << ' ' << b;
        if (op == 1) std::cout << ' ' << r(0, top);
        std::cout << '\n';
    }
}
