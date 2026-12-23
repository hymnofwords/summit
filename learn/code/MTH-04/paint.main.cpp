#include <iostream>
#include "paint.hpp"
int main() {
    int m, n, k;
    std::cin >> m >> n >> k;
    for (auto c : paint_counts(m, n, k)) std::cout << c << ' ';
    std::cout << '\n';
}
