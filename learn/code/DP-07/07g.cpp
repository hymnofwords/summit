#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int q = 1 + rng() % 8;
    std::cout << q << ' ' << rng() % 200 << '\n';
    while (q--) std::cout << 1 + rng() % (rng() % 2 ? 40 : 5000) << '\n';
}
