#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using ll = long long;
const ll BIG = 1LL << 60;
struct Tree {
    int n;
    std::vector<ll> low, extra;
    explicit Tree(int size) : n(size), low(4 * size, BIG), extra(4 * size, 0) {}
    void add(int l, int r, ll v, int k, int a, int b) {
        if (r < a || b < l) return;
        if (l <= a && b <= r) { low[k] += v; extra[k] += v; return; }
        int m = (a + b) / 2;
        add(l, r, v, 2 * k, a, m);
        add(l, r, v, 2 * k + 1, m + 1, b);
        low[k] = std::min(low[2 * k], low[2 * k + 1]) + extra[k];
    }
    void set(int i, ll v, int k, int a, int b) {
        if (a == b) { low[k] = v; return; }
        int m = (a + b) / 2;
        if (i <= m) set(i, v - extra[k], 2 * k, a, m);
        else set(i, v - extra[k], 2 * k + 1, m + 1, b);
        low[k] = std::min(low[2 * k], low[2 * k + 1]) + extra[k];
    }
    ll get(int l, int r, int k, int a, int b) const {
        if (r < a || b < l) return BIG;
        if (l <= a && b <= r) return low[k];
        int m = (a + b) / 2;
        return std::min(get(l, r, 2 * k, a, m), get(l, r, 2 * k + 1, m + 1, b)) + extra[k];
    }
};
int main() {
    int n, m, d;
    std::cin >> n >> m >> d;
    std::vector<ll> cost(n + 2, 0);
    for (int i = 1; i <= n; ++i) std::cin >> cost[i];
    std::vector<std::vector<std::pair<int, ll>>> ending(n + 1);
    while (m--) {
        int l, r;
        ll w;
        std::cin >> l >> r >> w;
        ending[r].push_back({l, w});
    }
    Tree t(n + 2);
    t.set(0, 0, 1, 0, n + 1);
    ll dp = 0;
    for (int i = 1; i <= n + 1; ++i) {
        for (auto [l, w] : ending[i - 1]) t.add(0, l - 1, w, 1, 0, n + 1);
        dp = cost[i] + t.get(std::max(0, i - d), i - 1, 1, 0, n + 1);
        t.set(i, dp, 1, 0, n + 1);
    }
    std::cout << dp << '\n';
}
