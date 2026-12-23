#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r(1, 30), top = r(0, 2) == 0 ? 1000000000 : 10, slope = r(0, 1) ? 1000000 : 5;
    std::cout << q << '\n';
    while (q--) {
        if (r(0, 1)) {
            auto [a, b] = r.range(-top, top);
            std::cout << 1 << ' ' << r(-slope, slope) << ' ' << r(-slope, slope) << ' ' << a << ' ' << b << '\n';
        } else std::cout << 2 << ' ' << r(-top, top) << '\n';
    }
}
