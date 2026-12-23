// Segment tree for range sums with point updates, contest version. Same input and output as segtree.teach.cpp.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Range sum, point assignment, O(log n) each. Ranges are inclusive [l, r], 0-indexed.
// Usage: Seg st(a); st.set(i, v); st.sum(l, r);
struct Seg {
    int n; vector<ll> t;
    Seg(const vector<ll>& a) : n(a.size()), t(4 * a.size()) { build(a, 1, 0, n - 1); }
    void build(const vector<ll>& a, int k, int lo, int hi) {
        if (lo == hi) { t[k] = a[lo]; return; }
        int m = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, m); build(a, 2 * k + 1, m + 1, hi);
        t[k] = t[2 * k] + t[2 * k + 1];
    }
    void set(int i, ll v, int k, int lo, int hi) {
        if (lo == hi) { t[k] = v; return; }
        int m = lo + (hi - lo) / 2;
        if (i <= m) set(i, v, 2 * k, lo, m); else set(i, v, 2 * k + 1, m + 1, hi);
        t[k] = t[2 * k] + t[2 * k + 1];
    }
    ll sum(int l, int r, int k, int lo, int hi) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return t[k];
        int m = lo + (hi - lo) / 2;
        return sum(l, r, 2 * k, lo, m) + sum(l, r, 2 * k + 1, m + 1, hi);
    }
    void set(int i, ll v) { set(i, v, 1, 0, n - 1); }
    ll sum(int l, int r) const { return sum(l, r, 1, 0, n - 1); }
};
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n; vector<ll> a(n); for (auto& v : a) cin >> v;
    Seg st(a);
    int q; cin >> q;
    while (q--) { string op; ll x, y; cin >> op >> x >> y; if (op == "set") st.set((int)x, y); else cout << st.sum((int)x, (int)y) << '\n'; }
}
