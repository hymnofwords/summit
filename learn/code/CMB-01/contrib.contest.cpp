// "Sum of all stretch totals", contest version.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const ll MOD = 1'000'000'007;
    int n; cin >> n;
// [region snippet]
    ll ans = 0;
    for (ll i = 0; i < n; i++) {
        ll x; cin >> x;
        x = (x % MOD + MOD) % MOD;
        ans = (ans + x * ((i + 1) * (n - i) % MOD)) % MOD;   // (i+1)(n-i) <= 10^10: fits before the %
    }
// [endregion]
    cout << ans << '\n';
}
