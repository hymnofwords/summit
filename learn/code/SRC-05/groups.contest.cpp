// Photo groups, contest version.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// First x in (lo, hi] with ok(x) true; ok is false...false true...true; lo is a "no", hi is a "yes".
template <class F> ll firstTrue(ll lo, ll hi, F ok) {
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> h(n);
    for (auto& v : h) cin >> v;
    auto mm = minmax_element(h.begin(), h.end());
    auto fits = [&](ll d) {
        int g = 1; ll lo = h[0], hi = h[0];
        for (ll x : h) {
            if (max(hi, x) - min(lo, x) > d) { ++g; lo = hi = x; }
            else { lo = min(lo, x); hi = max(hi, x); }
        }
        return g <= k;
    };
    cout << firstTrue(-1, *mm.second - *mm.first, fits) << "\n";
}
