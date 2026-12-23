#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 16), k = 1 + static_cast<int>(r() % 3);
    for (int i = 0; i < n; ++i) std::cout << static_cast<char>('a' + r() % static_cast<unsigned>(k));
    std::cout << "\n";
}
