#include <iostream>
#include "max.hpp"
// Input: n s, then n numbers. Output: the largest s XOR (XOR of a subset).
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
    std::cout << max_xor(basis, s) << '\n';
}
