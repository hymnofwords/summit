#include <iostream>
#include "lct.hpp"
#include "io.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    PathBooths f(read_fns(n));
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 3) { f.set(u, read_fn()); continue; }
        int v;
        std::cin >> v;
        if (type == 1) f.link(u, v);
        else if (type == 2) f.cut(u, v);
        else { long long x; std::cin >> x; std::cout << f.send(u, v, x) << '\n'; }
    }
}
