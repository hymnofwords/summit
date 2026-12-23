// The two-marker template as a reusable function, contest version.
// Input and output as firsttrue.teach.cpp: for each x, lower_bound and upper_bound as indices.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// First x in (lo, hi] with ok(x) true. Needs: ok is false...false true...true on (lo, hi],
// lo is a "no" and hi is a "yes" (either may be imaginary: ok is never called on lo or hi).
// Usage: ll i = firstTrue(-1, n, [&](ll m) { return a[m] >= x; });   // lower_bound as an index
template <class F> ll firstTrue(ll lo, ll hi, F ok) {
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

int main() {
    int n; cin >> n;
    vector<ll> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) {
        ll x; cin >> x;
        cout << firstTrue(-1, n, [&](ll m) { return a[m] >= x; }) << ' '
             << firstTrue(-1, n, [&](ll m) { return a[m] > x; }) << '\n';
    }
}
