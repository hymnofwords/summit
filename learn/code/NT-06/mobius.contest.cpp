#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// mu[1..n]: 0 if a square divides i, otherwise (-1)^(number of primes); linear sieve
vector<int> mobius(int n) {
    vector<int> mu(n + 1, 0), primes;
    vector<char> composite(n + 1, 0);
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!composite[i]) primes.push_back(i), mu[i] = -1;
        for (int p : primes) {
            if ((ll)i * p > n) break;
            composite[i * p] = 1;
            if (i % p == 0) break;                              // p * p divides i * p: mu stays 0
            mu[i * p] = -mu[i];
        }
    }
    return mu;
}
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
// strings of length n over k letters that are not a shorter block repeated, modulo MOD
ll primitiveStrings(int n, int k) {
    auto mu = mobius(n);
    ll total = 0;
    for (int d = 1; d <= n; ++d)
        if (n % d == 0) total += mu[d] * power(k, n / d);
    return (total % MOD + MOD) % MOD;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    cout << primitiveStrings(n, k) << "\n";
}
