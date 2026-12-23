#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// {coprime ordered pairs, sum of gcd(i, j)} over 1 <= i, j <= n
pair<ll, ll> pairSums(int n) {
    vector<int> mu(n + 1, 1), phi(n + 1), composite(n + 1, 0);
    iota(phi.begin(), phi.end(), 0);
    for (int p = 2; p <= n; ++p) {
        if (composite[p]) continue;
        for (int m = p; m <= n; m += p) composite[m] = 1, mu[m] = -mu[m], phi[m] -= phi[m] / p;
        for (ll m = (ll)p * p; m <= n; m += (ll)p * p) mu[m] = 0;      // a square factor
    }
    ll coprime = 0, total = 0;
    for (int d = 1; d <= n; ++d) {
        ll q = n / d;
        coprime += mu[d] * q * q;                                       // Mobius inversion
        total += phi[d] * q * q;                                        // gcd = sum of phi over common divisors
    }
    return {coprime, total};
}
// [endregion]
int main() {
    int n;
    cin >> n;
    auto [c, t] = pairSums(n);
    cout << c << " " << t << "\n";
}
