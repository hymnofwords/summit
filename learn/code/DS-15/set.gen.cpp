#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r.get(1, 60), top = r.get(1, 20);
    std::cout << q << '\n';
    for (int i = 0; i < q; ++i) {
        long long c = r.get(1, 5);
        std::cout << c << ' ' << (c == 5 ? r.get(0, top) : r.get(-top, top)) << '\n';
    }
}
