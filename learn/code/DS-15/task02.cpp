#include <iostream>
#include "seq.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    Sequence s;
    for (int i = 0; i < n; ++i) {
        long long x;
        std::cin >> x;
        s.insert(i, x);
    }
    while (q--) {
        int c, l;
        std::cin >> c >> l;
        if (c == 1) {
            int r, shift;
            std::cin >> r >> shift;
            int len = r - l + 1;
            shift %= len;
            // the last `shift` items of the block move to its front
            if (shift != 0) s.move(r - shift + 1, r, l);
        } else {
            std::cout << s.sum(l, l) << '\n';
        }
    }
}
