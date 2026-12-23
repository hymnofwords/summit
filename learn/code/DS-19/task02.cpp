// Cooling tanks: range floor square root, point assignment, range sum.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>
using ll = std::int64_t;
struct Tree {
    int n;
    std::vector<ll> sum, top;
    explicit Tree(const std::vector<ll>& v) : n(int(v.size())), sum(4 * v.size()), top(4 * v.size()) { build(1, 0, n - 1, v); }
    void pull(int k) { sum[k] = sum[2 * k] + sum[2 * k + 1]; top[k] = std::max(top[2 * k], top[2 * k + 1]); }
    void build(int k, int lo, int hi, const std::vector<ll>& v) {
        if (lo == hi) { sum[k] = top[k] = v[std::size_t(lo)]; return; }
        const int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, v);
        build(2 * k + 1, mid + 1, hi, v);
        pull(k);
    }
    static ll root(ll x) {
        ll r = ll(std::sqrt(double(x)));
        while (r * r > x) --r;
        while ((r + 1) * (r + 1) <= x) ++r;
        return r;
    }
    void cool(int k, int lo, int hi, int l, int r) {
        if (r < lo || hi < l || top[k] <= 1) return;
        if (lo == hi) { sum[k] = top[k] = root(sum[k]); return; }
        const int mid = (lo + hi) / 2;
        cool(2 * k, lo, mid, l, r);
        cool(2 * k + 1, mid + 1, hi, l, r);
        pull(k);
    }
    void set(int k, int lo, int hi, int i, ll v) {
        if (lo == hi) { sum[k] = top[k] = v; return; }
        const int mid = (lo + hi) / 2;
        if (i <= mid) set(2 * k, lo, mid, i, v);
        else set(2 * k + 1, mid + 1, hi, i, v);
        pull(k);
    }
    ll query(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return sum[k];
        const int mid = (lo + hi) / 2;
        return query(2 * k, lo, mid, l, r) + query(2 * k + 1, mid + 1, hi, l, r);
    }
};
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<ll> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    Tree t(v);
    while (q--) {
        int type, a;
        ll b;
        std::cin >> type >> a >> b;
        if (type == 1) t.cool(1, 0, n - 1, a, int(b));
        else if (type == 2) t.set(1, 0, n - 1, a, b);
        else std::cout << t.query(1, 0, n - 1, a, int(b)) << '\n';
    }
}
