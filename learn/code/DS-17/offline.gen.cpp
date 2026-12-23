#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r(1, 30), top = r(0, 1) ? 1000000000 : 6;
    std::cout << q << '\n';
    while (q--) {
        if (r(0, 1)) std::cout << 1 << ' ' << r(-top, top) << ' ' << r(-top, top) << ' ' << r(-9, 9) << '\n';
        else {
            auto [a, b] = r.range(-top, top);
            auto [c, d] = r.range(-top, top);
            std::cout << 2 << ' ' << a << ' ' << c << ' ' << b << ' ' << d << '\n';
        }
    }
}
