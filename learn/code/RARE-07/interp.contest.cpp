#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
// value at t of the polynomial of degree < m through m points with distinct x; O(m^2)
ll lagrange(const vector<pair<ll, ll>>& pts, ll t) {
    ll result = 0;
    for (size_t i = 0; i < pts.size(); ++i) {
        ll top = pts[i].second, bottom = 1;
        for (size_t j = 0; j < pts.size(); ++j) {
            if (j == i) continue;
            top = top * ((t - pts[j].first + MOD) % MOD) % MOD;                  // zero at every other x
            bottom = bottom * ((pts[i].first - pts[j].first + MOD) % MOD) % MOD;  // equals 1 at x_i
        }
        result = (result + top * power(bottom, MOD - 2)) % MOD;
    }
    return result;
}
// [endregion]
int main() {
    int m;
    ll t;
    cin >> m >> t;
    vector<pair<ll, ll>> pts(m);
    for (auto& [x, y] : pts) cin >> x >> y;
    cout << lagrange(pts, t) << "\n";
}
