#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        long long v = 0;
        if (op <= 3) std::cin >> v;
        long long s = 0, hi = a[l], lo = a[l];
        for (int i = l; i <= r; ++i) {
            if (op == 1) a[i] = std::min(a[i], v);
            if (op == 2) a[i] = std::max(a[i], v);
            if (op == 3) a[i] += v;
            s += a[i];
            hi = std::max(hi, a[i]);
            lo = std::min(lo, a[i]);
        }
        if (op > 3) std::cout << (op == 4 ? s : op == 5 ? hi : lo) << '\n';
    }
}
