#include <iostream>
#include "kth.hpp"
// Input: n q, n numbers, q lines "k x". Output: k-th smallest non-empty value or -1, and count below x.
int main() {
    int n, q;
    std::cin >> n >> q;
    XorBasis basis;
    for (int i = 0; i < n; ++i) {
        std::uint64_t v;
        std::cin >> v;
        basis.insert(v);
    }
    auto rows = reduced_basis(basis);
    bool zero_counts = basis.rank < n;  // a non-empty subset gives 0
    std::uint64_t total = (1ULL << basis.rank) - (zero_counts ? 0 : 1);
    while (q--) {
        std::uint64_t k, x;
        std::cin >> k >> x;
        if (k > total) std::cout << -1;
        else std::cout << kth_smallest(rows, zero_counts ? k - 1 : k);
        std::cout << ' ' << count_below(rows, x) << '\n';
    }
}
