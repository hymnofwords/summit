#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 10), q = r(1, 30), versions = 1;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r(-9, 9) << ' ';
    std::cout << '\n';
    while (q--) {
        long long op = r(1, 2);
        auto [a, b] = r.range(0, n - 1);
        std::cout << op << ' ' << r(0, versions - 1) << ' ' << a << ' ' << b;
        if (op == 1) {
            std::cout << ' ' << r(-9, 9);
            ++versions;
        }
        std::cout << '\n';
    }
}
