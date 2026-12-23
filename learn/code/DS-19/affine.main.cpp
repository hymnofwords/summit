#include <iostream>
#include "affine.hpp"
#include "io.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::int64_t> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    AffineTree tree(v);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1) { tree.update(l, r, read_fn()); continue; }
        const Node d = tree.query(l, r);
        if (type == 2) std::cout << d.sum << '\n';
        else if (type == 3) std::cout << d.sq << '\n';
        else std::cout << (d.wsum - (l - 1) * d.sum % P + P) % P << '\n';
    }
}
