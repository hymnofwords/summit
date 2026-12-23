#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using ll = long long;
// [region tree]
// AddMin t(n): t.set(i, v), t.add(l, r, v) on [l, r] inclusive, t.min() over all positions. O(log n).
struct AddMin {
    int n;
    std::vector<ll> low, extra;                        // low[k] already includes extra[k]
    explicit AddMin(int size) : n(size), low(4 * size, 1LL << 60), extra(4 * size, 0) {}
    void add(int l, int r, ll v, int k, int a, int b) {
        if (r < a || b < l) return;
        if (l <= a && b <= r) { low[k] += v; extra[k] += v; return; }
        int mid = (a + b) / 2;
        add(l, r, v, 2 * k, a, mid);
        add(l, r, v, 2 * k + 1, mid + 1, b);
        low[k] = std::min(low[2 * k], low[2 * k + 1]) + extra[k];
    }
    void set(int i, ll v, int k, int a, int b) {
        if (a == b) { low[k] = v; return; }
        int mid = (a + b) / 2;
        ll below = v - extra[k];                       // the notes above the leaf will be added back
        if (i <= mid) set(i, below, 2 * k, a, mid);
        else set(i, below, 2 * k + 1, mid + 1, b);
        low[k] = std::min(low[2 * k], low[2 * k + 1]) + extra[k];
    }
    void add(int l, int r, ll v) { add(l, r, v, 1, 0, n - 1); }
    void set(int i, ll v) { set(i, v, 1, 0, n - 1); }
    ll min() const { return low[1]; }
};
// [endregion]
// [region main]
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<ll> cost(n + 2, 0);
    for (int i = 1; i <= n; ++i) std::cin >> cost[i];
    std::vector<std::vector<std::pair<int, ll>>> endingAt(n + 1);
    while (m--) {
        int l, r;
        ll w;
        std::cin >> l >> r >> w;
        endingAt[r].push_back({l, w});
    }
    AddMin tree(n + 2);                                // unset positions hold a huge value
    tree.set(0, 0);
    ll dp = 0;
    for (int i = 1; i <= n + 1; ++i) {
        for (auto [l, w] : endingAt[i - 1]) tree.add(0, l - 1, w);
        dp = cost[i] + tree.min();                     // positions i and later are still huge
        tree.set(i, dp);
    }
    std::cout << dp << '\n';
}
// [endregion]
