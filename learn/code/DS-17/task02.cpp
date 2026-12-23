#include <algorithm>
#include <iostream>
#include "sparse.hpp"
int main() {
    int q;
    std::cin >> q;
    SparseCover seats(1000000000);
    long long last = 0;
    while (q--) {
        int op;
        long long a, len;
        std::cin >> op >> a >> len;
        long long l = (a + last) % 1000000000;
        long long r = std::min(999999999LL, l + len);
        seats.paint(l, r, op == 1);
        last = seats.count(0, 999999999);
        std::cout << last << '\n';
    }
}
