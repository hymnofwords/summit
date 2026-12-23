#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    auto pick = [&](int low, int high) { return std::uniform_int_distribution<int>(low, high)(rng); };
    int n = pick(1, 8);
    int shift = pick(0, 1) * 1000;
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << shift + pick(0, 6) << ' ' << pick(-50, 50) << '\n';
}
