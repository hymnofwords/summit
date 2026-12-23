// Tents on a line, contest version.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Largest x >= 0 with ok(x), where ok is true...true false...false and ok(0) is true. z must be a "no" or the answer's bound.
template <class F> ll largestOk(ll z, F ok) {
    ll x = 0;
    for (ll b = z; b >= 1; b /= 2)
        while (ok(x + b)) x += b;                    // jump while the landing spot is still a "yes"
    return x;
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (auto& v : a) cin >> v;
    sort(a.begin(), a.end());
    auto ok = [&](ll d) {
        int cnt = 1; ll last = a[0];
        for (ll v : a) if (v - last >= d) { ++cnt; last = v; }
        return cnt >= k;
    };
    cout << largestOk(a.back() - a.front(), ok) << "\n";
}
