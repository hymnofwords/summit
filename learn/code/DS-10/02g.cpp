#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    auto val = [&] { return static_cast<int>(rng() % 15) - 7; };
    int n = 1 + rng() % 20, q = 30;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << val() << ' ';
    std::cout << '\n';
    while (q--) {
        if (rng() % 3 == 0) std::cout << 1 << ' ' << rng() % n << ' ' << val() << '\n';
        else std::cout << 2 << ' ' << static_cast<int>(rng() % 31) - 12 << '\n';
    }
}
