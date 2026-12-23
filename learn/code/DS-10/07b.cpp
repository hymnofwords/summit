#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) { int i; std::cin >> i; std::cin >> a[i]; continue; }
        int l, r, x, best = INT_MAX;
        std::cin >> l >> r >> x;
        if (type == 2) { std::cout << std::count(a.begin() + l, a.begin() + r + 1, x) << '\n'; continue; }
        for (int i = l; i <= r; ++i) if (a[i] >= x) best = std::min(best, a[i]);
        if (best == INT_MAX) std::cout << "-\n"; else std::cout << best << '\n';
    }
}
