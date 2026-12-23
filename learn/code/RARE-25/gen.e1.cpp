#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    auto pick = [&](int low, int high) { return std::uniform_int_distribution<int>(low, high)(rng); };
    int n = pick(1, 7);
    std::cout << n << ' ' << pick(0, 8) << '\n';
    for (int i = 0; i < n; ++i) std::cout << pick(-20, 20) << ' ' << pick(-20, 20) << ' ' << pick(1, 5) << '\n';
}
