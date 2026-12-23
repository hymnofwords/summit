#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 12), q = 30;
    for (int i = 0; i < n; ++i) std::cout << static_cast<char>('a' + r() % 2);
    std::cout << "\n" << q << "\n";
    for (int i = 0; i < q; ++i) {
        int a = static_cast<int>(r() % static_cast<unsigned>(n)), b = static_cast<int>(r() % static_cast<unsigned>(n));
        if (r() % 3 == 0) std::cout << "= " << a << " " << static_cast<char>('a' + r() % 2) << "\n";
        else std::cout << "? " << std::min(a, b) << " " << std::max(a, b) + 1 << "\n";
    }
}
