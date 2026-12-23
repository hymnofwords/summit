#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 12);
    unsigned top = (r() % 4 == 0) ? (1u << 30) : 16u;
    std::cout << n << "\n";
    for (int i = 0; i < n; ++i) std::cout << r() % top << " ";
    std::cout << "\n";
}
