// The bottom-up segment tree for any card type, contest version. Same input and output as merge.teach.cpp.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Bottom-up segment tree, any n, 2n memory. T needs static leaf(ll), merge(left, right) (associative) and id()
// (the neutral card). The query keeps a left and a right result, so merge need not be commutative.
// Usage: BU<MinCount> st(a); st.set(i, v); st.get(l, r);   (inclusive, 0-indexed)
template <class T> struct BU {
    int n; vector<T> t;
    BU(const vector<ll>& a) : n(a.size()), t(2 * a.size()) {
        for (int i = 0; i < n; i++) t[n + i] = T::leaf(a[i]);
        for (int k = n - 1; k >= 1; k--) t[k] = T::merge(t[2 * k], t[2 * k + 1]);
    }
    void set(int i, ll v) {
        t[i += n] = T::leaf(v);
        for (i /= 2; i >= 1; i /= 2) t[i] = T::merge(t[2 * i], t[2 * i + 1]);
    }
    T get(int l, int r) const {
        T left = T::id(), right = T::id();
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {          // half-open [l, r) inside the loop
            if (l & 1) left = T::merge(left, t[l++]);
            if (r & 1) right = T::merge(t[--r], right);
        }
        return T::merge(left, right);
    }
};
struct MinCount {
    ll v; int c;
    static MinCount leaf(ll x) { return {x, 1}; }
    static MinCount id() { return {LLONG_MAX, 0}; }
    static MinCount merge(const MinCount& a, const MinCount& b) {
        if (a.v != b.v) return a.v < b.v ? a : b;
        return {a.v, a.c + b.c};
    }
};
struct Stretch {
    static constexpr ll NEG = -2'000'000'000'000'000'000LL;   // "minus infinity" with room to add two of them
    ll sum, pre, suf, best;
    static Stretch leaf(ll x) { return {x, x, x, x}; }
    static Stretch id() { return {0, NEG, NEG, NEG}; }
    static Stretch merge(const Stretch& a, const Stretch& b) {
        return {a.sum + b.sum, max(a.pre, a.sum + b.pre), max(b.suf, b.sum + a.suf), max({a.best, b.best, a.suf + b.pre})};
    }
};
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n; vector<ll> a(n); for (auto& v : a) cin >> v;
    BU<MinCount> mn(a); BU<Stretch> bs(a);
    int q; cin >> q;
    while (q--) {
        string op; ll x, y; cin >> op >> x >> y;
        if (op == "set") { mn.set((int)x, y); bs.set((int)x, y); }
        else if (op == "min") { auto c = mn.get((int)x, (int)y); cout << c.v << ' ' << c.c << '\n'; }
        else cout << bs.get((int)x, (int)y).best << '\n';
    }
}
