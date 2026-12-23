#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 14), k = 1 + static_cast<int>(r() % 3), q = 20;
    for (int i = 0; i < n; ++i) std::cout << static_cast<char>('a' + r() % static_cast<unsigned>(k));
    std::cout << "\n" << q << "\n";
    for (int i = 0; i < q; ++i) {
        int a = static_cast<int>(r() % static_cast<unsigned>(n)), b = static_cast<int>(r() % static_cast<unsigned>(n));
        if (a > b) std::swap(a, b);
        std::cout << a << " " << b + 1 << "\n";
    }
}
