#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
ll inverse(ll a) { return power(a, MOD - 2); }
int main() {
    int n, k;
    cin >> n >> k;
    ll all = 1, total = 0;
    for (int i = 0; i < k; ++i) all *= n;
    for (ll code = 0; code < all; ++code) {
        set<int> s;
        ll c = code;
        for (int i = 0; i < k; ++i) s.insert(c % n), c /= n;
        total += s.size();
    }
    cout << total % MOD * inverse(all) % MOD << "\n";
}
