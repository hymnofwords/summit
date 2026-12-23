#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long s = r.get(1, 60);
    std::cout << s << ' ' << r.get(1, s) << '\n';
}
