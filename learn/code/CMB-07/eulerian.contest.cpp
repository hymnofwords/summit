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
// permutations of n with exactly k descents (Eulerian numbers), and 1^p + ... + n^p
vector<ll> eulerian(int n) {
    vector<ll> a{1};
    for (int i = 2; i <= n; ++i) {
        vector<ll> b(i, 0);
        for (int k = 0; k < i; ++k) {
            if (k < i - 1) b[k] = (b[k] + (k + 1) * a[k]) % MOD;      // insert i without adding a descent
            if (k > 0) b[k] = (b[k] + (i - k) * a[k - 1]) % MOD;      // insert i and add one
        }
        a = b;
    }
    return a;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    auto a = eulerian(n);
    cout << (k < (int)a.size() ? a[k] : 0) << "\n";
}
