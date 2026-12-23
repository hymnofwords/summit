// "Teams with a captain", contest version.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1'000'000'007;

ll pw(ll b, ll e) { ll r = 1; b %= MOD; for (; e > 0; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }

int main() {
    int t; cin >> t;
    while (t--) {
        ll n; int c; cin >> n >> c;
// [region snippet]
        ll ans = 0;
        if (n >= c) ans = (c == 1 ? n % MOD : n % MOD * ((n - 1) % MOD) % MOD) * pw(2, n - c) % MOD;
// [endregion]
        cout << ans << '\n';
    }
}
