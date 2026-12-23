#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::stoul(argv[1])));
    const int letters = 1 + static_cast<int>(rng() % 4);
    const int limit = letters <= 2 ? 12 : letters == 3 ? 8 : 6;
    const int queries = 1 + static_cast<int>(rng() % 4);
    std::cout << letters << ' ' << queries << '\n';
    for (int i = 0; i < queries; ++i) std::cout << 1 + rng() % limit << '\n';
}
