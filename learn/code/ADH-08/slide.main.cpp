#include <iostream>
#include "slide.hpp"
int main() {
    int R, C;
    std::cin >> R >> C;
    std::vector<int> b(R * C);
    for (int& x : b) std::cin >> x;
    std::cout << (solvable(R, C, b) ? "YES" : "NO") << '\n';
}
