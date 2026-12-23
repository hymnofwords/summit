#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r(1, 30), top = r(0, 1) ? 999999999 : 15;
    std::cout << q << '\n';
    while (q--) {
        long long op = r(1, 3);
        if (op == 1) std::cout << 1 << ' ' << r(0, top) << ' ' << r(0, 5) << '\n';
        else if (op == 2) {
            auto [a, b] = r.range(0, top);
            std::cout << 2 << ' ' << a << ' ' << b << '\n';
        } else std::cout << 3 << ' ' << r(1, 25) << '\n';
    }
}
