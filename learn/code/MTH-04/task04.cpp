#include <iostream>
#include "bricks.hpp"
int main() {
    long long m, n, a, b;
    std::cin >> m >> n >> a >> b;
    std::cout << (can_tile(m, n, a, b) ? "YES" : "NO") << '\n';
}
