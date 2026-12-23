#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << "5\n";
    for (int i = 0; i < 5; ++i) {
        long long top = r.get(0, 1) ? 40 : 1'000'000'000'000LL;
        std::cout << r.get(1, top) << ' ' << r.get(1, top) << '\n';
    }
}
