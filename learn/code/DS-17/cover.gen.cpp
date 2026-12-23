#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r(1, 30), top = r(0, 1) ? 999999999 : 12;
    std::cout << q << '\n';
    while (q--) {
        auto [a, b] = r.range(0, top);
        std::cout << r(4, 6) << ' ' << a << ' ' << b << '\n';
    }
}
