#include <iostream>
#include "basis.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    XorBasis basis;
    while (n--) {
        std::uint64_t x;
        std::cin >> x;
        basis.insert(x);
    }
    std::cout << (1ULL << basis.rank) << '\n';
    while (q--) {
        std::uint64_t t;
        std::cin >> t;
        std::cout << (basis.contains(t) ? "YES\n" : "NO\n");
    }
}
