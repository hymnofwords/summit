// Walking down a segment tree, contest version. Same input and output as descend.teach.cpp.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Sum + max + min tree with descents, O(log n) each. Values >= 0 for kth. 0-indexed.
// Usage: Walk w(a); w.set(i, v); w.kth(k); w.first(x, p); w.minpos();
struct Walk {
    int n; vector<ll> s, mx, mn;
    Walk(const vector<ll>& a) : n(a.size()), s(4 * n), mx(4 * n), mn(4 * n) { build(a, 1, 0, n - 1); }
    void pull(int k) { s[k] = s[2*k] + s[2*k+1]; mx[k] = max(mx[2*k], mx[2*k+1]); mn[k] = min(mn[2*k], mn[2*k+1]); }
    void build(const vector<ll>& a, int k, int lo, int hi) {
        if (lo == hi) { s[k] = mx[k] = mn[k] = a[lo]; return; }
        int m = (lo + hi) / 2; build(a, 2*k, lo, m); build(a, 2*k+1, m+1, hi); pull(k);
    }
    void set(int i, ll v, int k, int lo, int hi) {
        if (lo == hi) { s[k] = mx[k] = mn[k] = v; return; }
        int m = (lo + hi) / 2; if (i <= m) set(i, v, 2*k, lo, m); else set(i, v, 2*k+1, m+1, hi); pull(k);
    }
    void set(int i, ll v) { set(i, v, 1, 0, n - 1); }
    int kth(ll k) const {                       // smallest i with prefix sum >= k, or -1
        if (s[1] < k) return -1;
        int k2 = 1, lo = 0, hi = n - 1;
        while (lo < hi) { int m = (lo + hi) / 2; if (s[2*k2] >= k) k2 = 2*k2, hi = m; else k -= s[2*k2], k2 = 2*k2+1, lo = m + 1; }
        return lo;
    }
    int minpos() const {                        // first position of the global minimum
        int k = 1, lo = 0, hi = n - 1;
        while (lo < hi) { int m = (lo + hi) / 2; if (mn[2*k] == mn[k]) k = 2*k, hi = m; else k = 2*k+1, lo = m + 1; }
        return lo;
    }
    int first(ll x, int p, int k, int lo, int hi) const {   // smallest i >= p with a[i] >= x, or -1
        if (hi < p || mx[k] < x) return -1;
        if (lo == hi) return lo;
        int m = (lo + hi) / 2, r = first(x, p, 2*k, lo, m);
        return r != -1 ? r : first(x, p, 2*k+1, m+1, hi);
    }
    int first(ll x, int p) const { return first(x, p, 1, 0, n - 1); }
};
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n; vector<ll> a(n); for (auto& v : a) cin >> v;
    Walk w(a);
    int q; cin >> q;
    while (q--) {
        string op; cin >> op;
        if (op == "set") { int i; ll v; cin >> i >> v; w.set(i, v); }
        else if (op == "kth") { ll k; cin >> k; cout << w.kth(k) << '\n'; }
        else if (op == "first") { ll x; int p; cin >> x >> p; cout << w.first(x, p) << '\n'; }
        else { int u, v; cin >> u >> v; cout << w.minpos() << '\n'; }
    }
}
