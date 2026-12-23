#include <iostream>
#include "count.hpp"
#include "max.hpp"
int main() {
    int n;
    std::uint64_t s;
    std::cin >> n >> s;
    XorBasis basis;
    for (int i = 0; i < n; ++i) {
        std::uint64_t x;
        std::cin >> x;
        basis.insert(x);
    }
    std::cout << max_xor(basis, s) << ' ' << power_mod(2, n - basis.rank) << '\n';
}
