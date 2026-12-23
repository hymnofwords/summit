#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 12);
    int top = (r() % 4 == 0) ? (1 << 30) : 16;
    std::cout << n << " " << r() % static_cast<unsigned>(top) << "\n";
    for (int i = 0; i < n; ++i) std::cout << r() % static_cast<unsigned>(top) << " ";
    std::cout << "\n";
}
