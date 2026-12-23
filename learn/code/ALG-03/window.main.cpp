#include <iostream>
#include <vector>
#include "window.hpp"
// Input: n q, n numbers, q pairs l r (1-based). Output: largest subset XOR inside a[l..r].
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<LatestBasis> prefix(n + 1);
    for (int i = 1; i <= n; ++i) {
        std::uint64_t x;
        std::cin >> x;
        prefix[i] = prefix[i - 1];
        prefix[i].insert(x, i);
    }
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << prefix[r].max_from(l) << '\n';
    }
}
