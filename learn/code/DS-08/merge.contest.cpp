// Segment tree with cards, contest version. Same input and output as merge.teach.cpp.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Point update, range query for any card type T with static T leaf(ll) and static T merge(T left, T right).
// merge must be associative; it need not be commutative (left part is always passed first).
// Usage: Seg<MinCount> st(a); st.set(i, v); MinCount c = st.get(l, r);   (inclusive, 0-indexed)
template <class T> struct Seg {
    int n; vector<T> t;
    Seg(const vector<ll>& a) : n(a.size()), t(4 * a.size()) { build(a, 1, 0, n - 1); }
    void build(const vector<ll>& a, int k, int lo, int hi) {
        if (lo == hi) { t[k] = T::leaf(a[lo]); return; }
        int m = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, m); build(a, 2 * k + 1, m + 1, hi);
        t[k] = T::merge(t[2 * k], t[2 * k + 1]);
    }
    void set(int i, ll v, int k, int lo, int hi) {
        if (lo == hi) { t[k] = T::leaf(v); return; }
        int m = lo + (hi - lo) / 2;
        if (i <= m) set(i, v, 2 * k, lo, m); else set(i, v, 2 * k + 1, m + 1, hi);
        t[k] = T::merge(t[2 * k], t[2 * k + 1]);
    }
    T get(int l, int r, int k, int lo, int hi) const {   // [l, r] must overlap [lo, hi]
        if (l <= lo && hi <= r) return t[k];
        int m = lo + (hi - lo) / 2;
        if (r <= m) return get(l, r, 2 * k, lo, m);
        if (l > m) return get(l, r, 2 * k + 1, m + 1, hi);
        return T::merge(get(l, r, 2 * k, lo, m), get(l, r, 2 * k + 1, m + 1, hi));
    }
    void set(int i, ll v) { set(i, v, 1, 0, n - 1); }
    T get(int l, int r) const { return get(l, r, 1, 0, n - 1); }
};
struct MinCount {                 // minimum and how many times it appears
    ll v; int c;
    static MinCount leaf(ll x) { return {x, 1}; }
    static MinCount merge(const MinCount& a, const MinCount& b) {
        if (a.v != b.v) return a.v < b.v ? a : b;
        return {a.v, a.c + b.c};
    }
};
struct Stretch {                  // maximum sum of a non-empty run of neighbours
    ll sum, pre, suf, best;
    static Stretch leaf(ll x) { return {x, x, x, x}; }
    static Stretch merge(const Stretch& a, const Stretch& b) {
        return {a.sum + b.sum, max(a.pre, a.sum + b.pre), max(b.suf, b.sum + a.suf), max({a.best, b.best, a.suf + b.pre})};
    }
};
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n; vector<ll> a(n); for (auto& v : a) cin >> v;
    Seg<MinCount> mn(a); Seg<Stretch> bs(a);
    int q; cin >> q;
    while (q--) {
        string op; ll x, y; cin >> op >> x >> y;
        if (op == "set") { mn.set((int)x, y); bs.set((int)x, y); }
        else if (op == "min") { auto c = mn.get((int)x, (int)y); cout << c.v << ' ' << c.c << '\n'; }
        else cout << bs.get((int)x, (int)y).best << '\n';
    }
}
