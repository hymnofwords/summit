#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    auto pick = [&](int low, int high) { return std::uniform_int_distribution<int>(low, high)(rng); };
    int n = pick(1, 7);
    int span = pick(0, 3) == 0 ? 2 : 20;     // small spans give duplicates and straight lines
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << pick(-span, span) << ' ' << pick(-span, span) << ' ' << pick(1, 5) << '\n';
}
