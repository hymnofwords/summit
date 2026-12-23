#include <iostream>
#include "kth.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    XorBasis basis;
    for (int i = 0; i < n; ++i) {
        std::uint64_t x;
        std::cin >> x;
        basis.insert(x);
    }
    auto rows = reduced_basis(basis);
    bool zero_counts = basis.rank < n;
    std::uint64_t total = (1ULL << basis.rank) - (zero_counts ? 0 : 1);
    while (q--) {
        std::uint64_t k;
        std::cin >> k;
        if (k > total) std::cout << -1 << '\n';
        else std::cout << kth_smallest(rows, zero_counts ? k - 1 : k) << '\n';
    }
}
