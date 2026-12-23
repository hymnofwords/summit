#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 9), q = r(1, 30), top = r(0, 3) == 0 ? 1000000000 : 6;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r(-top, top) << ' ';
    std::cout << '\n';
    while (q--) {
        long long op = r(1, 6);
        auto [a, b] = r.range(0, n - 1);
        std::cout << op << ' ' << a << ' ' << b;
        if (op <= 3) std::cout << ' ' << r(-top, top);
        std::cout << '\n';
    }
}
