#include <iostream>
#include "seq.hpp"
#include "io.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    Seq s;
    for (const Fn& f : read_fns(n)) s.append(f);
    while (q--) {
        int type, l;
        std::cin >> type >> l;
        if (type == 3) { s.set(l, read_fn()); continue; }
        int r;
        std::cin >> r;
        if (type == 1) s.reverse(l, r);
        else if (type == 2) { int p; std::cin >> p; s.move(l, r, p); }
        else { long long x; std::cin >> x; std::cout << s.get(l, r)(x) << '\n'; }
    }
}
