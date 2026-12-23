#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 9), q = r(1, 40), top = r(0, 2) == 0 ? 1000000 : 6, now = 0;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r(-top, top) << ' ' << r(-top, top) << '\n';
    while (q--) {
        long long op = r(1, 3);
        if (op == 1) {
            now += r(0, top);
            std::cout << 1 << ' ' << now << '\n';
        } else if (op == 2) std::cout << 2 << ' ' << r(0, n - 1) << ' ' << r(-top, top) << ' ' << r(-top, top) << '\n';
        else {
            auto [a, b] = r.range(0, n - 1);
            std::cout << 3 << ' ' << a << ' ' << b << '\n';
        }
    }
}
