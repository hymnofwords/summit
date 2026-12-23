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
// expected number of cycles in a random permutation of n: the harmonic number H_n, modulo a prime
ll expectedCycles(int n) {
    ll sum = 0;
    for (int i = 1; i <= n; ++i) sum = (sum + inverse(i)) % MOD;     // an element closes a cycle with chance 1/i
    return sum;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    cout << expectedCycles(n) << "\n";
}
