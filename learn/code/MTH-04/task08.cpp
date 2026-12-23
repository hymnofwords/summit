#include <iostream>
#include "machine.hpp"
int main() {
    int t;
    std::cin >> t;
    while (t--) {
        std::uint64_t x, y;
        std::cin >> x >> y;
        Run r = binary_gcd(x, y);
        std::cout << r.gcd << ' ' << r.steps << '\n';
    }
}
