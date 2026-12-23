// Clinic queues: add, join, raise all, clear everything below a line.
#include <iostream>
#include <vector>
#include "leftist.hpp"
int main() {
    int k, q;
    std::cin >> k >> q;
    Leftist heap;
    std::vector<int> root(static_cast<std::size_t>(k), 0);
    while (q--) {
        int type, h;
        std::cin >> type >> h;
        int& r = root[static_cast<std::size_t>(h - 1)];
        if (type == 1) {
            long long x;
            std::cin >> x;
            const int fresh = heap.make(x);
            r = heap.merge(r, fresh);
        } else if (type == 2) {
            int g;
            std::cin >> g;
            if (g != h) { r = heap.merge(r, root[static_cast<std::size_t>(g - 1)]); root[static_cast<std::size_t>(g - 1)] = 0; }
        } else if (type == 3) {
            long long d;
            std::cin >> d;
            heap.shift(r, d);
        } else {
            long long x;
            std::cin >> x;
            int gone = 0;
            while (r && heap.t[static_cast<std::size_t>(r)].key < x) { r = heap.pop(r); ++gone; }
            std::cout << gone << '\n';
        }
    }
}
