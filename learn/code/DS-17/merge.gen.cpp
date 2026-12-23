#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r(1, 14), colours = r(1, 6);
    std::cout << n << ' ' << colours << '\n';
    for (int i = 0; i < n; ++i) std::cout << r(0, colours - 1) << ' ';
    std::cout << '\n';
    bool chain = r(0, 3) == 0;
    for (long long i = 1; i < n; ++i) std::cout << (chain ? i - 1 : r(0, i - 1)) << ' ' << i << '\n';
}
