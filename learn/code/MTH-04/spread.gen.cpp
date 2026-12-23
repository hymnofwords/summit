#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long n = r.get(1, 40);
    std::cout << n << " 5\n";
    for (int i = 0; i < 5; ++i) std::cout << r.get(1, n) << ' ';
    std::cout << '\n';
}
