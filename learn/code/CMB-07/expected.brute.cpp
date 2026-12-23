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
    int n;
    cin >> n;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll total = 0, count = 0;
    do {
        vector<int> seen(n, 0);
        for (int i = 0; i < n; ++i)
            if (!seen[i]) {
                ++total;
                for (int j = i; !seen[j]; j = p[j]) seen[j] = 1;
            }
        ++count;
    } while (next_permutation(p.begin(), p.end()));
    cout << total % MOD * inverse(count) % MOD << "\n";
}
