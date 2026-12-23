// Price file: range a*x+b, range sum of squares.
#include <iostream>
#include "affine.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::int64_t> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    AffineTree tree(v);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1) {
            Fn f;
            std::cin >> f.a >> f.b;
            tree.update(l, r, f);
        } else std::cout << tree.query(l, r).sq << '\n';
    }
}
