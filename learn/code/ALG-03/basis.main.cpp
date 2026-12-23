#include <iostream>
#include "basis.hpp"
#include "compact.hpp"
// Input: n q, n numbers, q targets. Output: rank, then YES/NO per target.
int main() {
    int n, q;
    std::cin >> n >> q;
    XorBasis basis;
    Basis compact;
    for (int i = 0; i < n; ++i) {
        std::uint64_t x;
        std::cin >> x;
        bool fresh = basis.insert(x);
        if (compact.add(x) != fresh) std::cout << "MISMATCH\n";
    }
    std::cout << basis.rank << '\n';
    while (q--) {
        std::uint64_t t;
        std::cin >> t;
        std::cout << (basis.contains(t) ? "YES\n" : "NO\n");
    }
}
