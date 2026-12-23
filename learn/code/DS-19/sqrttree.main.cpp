#include <iostream>
#include "sqrttree.hpp"
#include "io.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    const SqrtTree table(read_fns(n));
    while (q--) {
        int l, r;
        long long x;
        std::cin >> l >> r >> x;
        std::cout << table.get(l, r)(x) << '\n';
    }
}
