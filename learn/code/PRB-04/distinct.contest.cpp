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
// expected number of different faces seen in k throws of an n-sided die, modulo a prime
ll expectedDistinct(ll n, ll k) {
    ll missOne = (n - 1) % MOD * inverse(n) % MOD;          // one throw avoids a given face
    ll seen = (1 - power(missOne, k) + MOD) % MOD;          // that face appears at least once
    return n % MOD * seen % MOD;                            // add over all faces
}
// [endregion]
int main() {
    ll n, k;
    cin >> n >> k;
    cout << expectedDistinct(n, k) << "\n";
}
