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
ll inverse(ll a) { return power(a, MOD - 2); }
// chance of reaching N before 0, starting at a, winning each step with probability x/y
ll reachTop(ll a, ll N, ll x, ll y) {
    ll p = x % MOD * inverse(y) % MOD;
    ll r = (1 - p + MOD) % MOD * inverse(p) % MOD;          // q / p
    if (r == 1) return a % MOD * inverse(N) % MOD;          // fair game
    return (1 - power(r, a) + MOD) % MOD * inverse((1 - power(r, N) + MOD) % MOD) % MOD;
}
// [endregion]
int main() {
    ll a, N, x, y;
    cin >> a >> N >> x >> y;
    cout << reachTop(a, N, x, y) << "\n";
}
