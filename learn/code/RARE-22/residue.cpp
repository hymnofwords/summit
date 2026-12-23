// Input: n q limit, then "1 x" (toggle x) or "2 k r" (count).
#include <iostream>
#include "residue.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q, limit;
    std::cin >> n >> q >> limit;
    Residues set(n, limit);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int x;
            std::cin >> x;
            set.toggle(x);
        } else {
            int k, r;
            std::cin >> k >> r;
            std::cout << set.count(k, r) << '\n';
        }
    }
}
