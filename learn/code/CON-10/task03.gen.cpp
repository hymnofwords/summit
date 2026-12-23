#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::stoul(argv[1])));
    const int n = 1 + static_cast<int>(rng() % 6);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) {
        std::string w;
        const int len = 1 + static_cast<int>(rng() % 6);
        for (int j = 0; j < len; ++j) w += static_cast<char>('a' + rng() % 2);
        std::cout << w << '\n';
    }
}
