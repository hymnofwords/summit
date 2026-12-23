#include <iostream>
#include "gauss.hpp"
#include "merge.hpp"
// Input: k m, then k equation rows. Output: number of solutions (0 or 2^free) and whether
// the printed solution works, then the shared rank of the two halves of the rows.
int main() {
    int k, m;
    std::cin >> k >> m;
    std::vector<std::uint64_t> rows(k);
    for (auto& r : rows) std::cin >> r;
    Solution s = solve_gf2(rows, m);
    std::cout << (s.possible ? (1ULL << s.free_variables) : 0ULL) << '\n';
    if (s.possible)
        for (std::uint64_t r : rows) {
            int parity = std::popcount(r & s.one) & 1;  // r's right-side bit is outside s.one
            if (parity != static_cast<int>((r >> m) & 1)) std::cout << "BAD\n";
        }
    XorBasis a, b;
    for (int i = 0; i < k; ++i) (i < k / 2 ? a : b).insert(rows[i]);
    std::cout << shared_rank(a, b) << '\n';
}
