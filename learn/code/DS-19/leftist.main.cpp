#include <iostream>
#include "leftist.hpp"
int main() {
    int k, q;
    std::cin >> k >> q;
    Leftist heap;
    std::vector<int> root(static_cast<std::size_t>(k), 0);
    while (q--) {
        int type, h;
        std::cin >> type >> h;
        int& r = root[static_cast<std::size_t>(h)];
        if (type == 1) {
            long long x;
            std::cin >> x;
            const int fresh = heap.make(x);          // make first: it may move the node array
            r = heap.merge(r, fresh);
        } else if (type == 3) {
            int g;
            std::cin >> g;
            if (g != h) { r = heap.merge(r, root[static_cast<std::size_t>(g)]); root[static_cast<std::size_t>(g)] = 0; }
        } else if (type == 4) {
            long long d;
            std::cin >> d;
            heap.shift(r, d);
        } else {
            std::cout << (r ? heap.t[static_cast<std::size_t>(r)].key : -1) << '\n';
            if (type == 2 && r) r = heap.pop(r);
        }
    }
}
