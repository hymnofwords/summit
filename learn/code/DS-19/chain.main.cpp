#include <iostream>
#include "chain.hpp"
#include "io.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    Chain c(read_fns(n));
    while (q--) {
        int type, i;
        std::cin >> type >> i;
        if (type == 1) { c.set(i, read_fn()); continue; }
        int r;
        long long x;
        std::cin >> r >> x;
        std::cout << c.get(i, r)(x) << '\n';
    }
}
