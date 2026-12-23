#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region tree]
struct Fading {
    int size = 1;
    vector<ll> sum, high;
    explicit Fading(const vector<ll>& a) {
        while (size < (int)a.size()) size *= 2;
        sum.assign(2 * size, 0), high.assign(2 * size, 0);
        for (size_t i = 0; i < a.size(); ++i) sum[size + i] = high[size + i] = a[i];
        for (int v = size - 1; v > 0; --v) pull(v);
    }
    void pull(int v) {
        sum[v] = sum[2 * v] + sum[2 * v + 1];
        high[v] = max(high[2 * v], high[2 * v + 1]);
    }
    // apply `change` to every value in [l, r); skip a block when idle(largest value) says nothing would happen
    template <class Idle, class Change>
    void update(int l, int r, Idle idle, Change change, int v = 1, int lo = 0, int hi = -1) {
        if (hi < 0) hi = size;
        if (r <= lo || hi <= l || idle(high[v])) return;
        if (hi - lo == 1) {
            sum[v] = high[v] = change(sum[v]);
            return;
        }
        int mid = (lo + hi) / 2;
        update(l, r, idle, change, 2 * v, lo, mid);
        update(l, r, idle, change, 2 * v + 1, mid, hi);
        pull(v);
    }
    ll total(int l, int r) const {
        ll s = 0;
        for (l += size, r += size; l < r; l /= 2, r /= 2) {
            if (l & 1) s += sum[l++];
            if (r & 1) s += sum[--r];
        }
        return s;
    }
};
// [endregion]
ll floorRoot(ll x) {
    ll r = (ll)sqrtl((long double)x);
    while (r * r > x) --r;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r;
}
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    Fading t(a);
    while (q--) {
        int type, l, r;
        cin >> type >> l >> r;
        // [region uses]
        if (type == 1) {                              // square roots, rounded down: 0 and 1 stay as they are
            t.update(l, r, [](ll top) { return top <= 1; }, floorRoot);
        } else if (type == 2) {                       // remainders: values below m stay as they are
            ll m;
            cin >> m;
            t.update(l, r, [m](ll top) { return top < m; }, [m](ll x) { return x % m; });
        } else if (type == 3) {                       // set one value (r is the new value here)
            t.update(l, l + 1, [](ll) { return false; }, [r](ll) { return (ll)r; });
        } else cout << t.total(l, r) << "\n";
        // [endregion]
    }
}
