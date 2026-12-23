#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::stoul(argv[1])));
    const int letters = 1 + static_cast<int>(rng() % 4);
    const int limit = letters <= 2 ? 14 : letters == 3 ? 8 : 7;
    std::cout << letters << ' ' << 1 + static_cast<int>(rng() % limit) << '\n';
}
