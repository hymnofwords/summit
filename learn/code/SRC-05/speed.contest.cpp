// Courier piles, contest version: the jump-halving loop.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Smallest x >= 1 with ok(x), where ok is false...false true...true and ok(z) is true for the starting jump z.
template <class F> ll smallestOk(ll z, F ok) {
    ll x = 0;                                        // x stays a "no" (0 is imaginary)
    for (ll b = z; b >= 1; b /= 2)
        while (!ok(x + b)) x += b;                   // walk right while the next step still lands on a "no"
    return x + 1;
}
// [endregion]

int main() {
    int n; ll H;
    cin >> n >> H;
    vector<ll> p(n);
    for (auto& v : p) cin >> v;
    ll z = *max_element(p.begin(), p.end());
    cout << smallestOk(z, [&](ll s) { ll h = 0; for (ll v : p) h += (v + s - 1) / s; return h <= H; }) << "\n";
}
