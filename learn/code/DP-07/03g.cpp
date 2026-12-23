#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 11;
    std::cout << n << ' ' << 1 + rng() % 5 << ' ' << rng() % 4 << '\n';
    for (int i = 0; i < n; ++i) { int s = rng() % 25; std::cout << s << ' ' << s + 1 + rng() % 8 << ' ' << 1 + rng() % 30 << '\n'; }
}
