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
struct Coprime {
    vector<ll> mertens;                                         // prefix sums of mu
    explicit Coprime(int limit) : mertens(limit + 1, 0) {
        auto mu = mobius(limit);
        for (int i = 1; i <= limit; ++i) mertens[i] = mertens[i - 1] + mu[i];
    }
    // pairs (i, j), 1 <= i <= n, 1 <= j <= m, with gcd 1; O(sqrt n + sqrt m)
    ll pairs(int n, int m) const {
        ll total = 0;
        for (int d = 1, last; d <= min(n, m); d = last + 1) {
            last = min(n / (n / d), m / (m / d));                // both quotients stay the same
            total += (mertens[last] - mertens[d - 1]) * (ll)(n / d) * (m / d);
        }
        return total;
    }
};
// sum of gcd(i, j) over the same pairs: gcd = sum of phi(d) over common divisors d
ll gcdSum(int n, int m) {
    int limit = min(n, m);
    vector<ll> phi(limit + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int p = 2; p <= limit; ++p)
        if (phi[p] == p)
            for (int k = p; k <= limit; k += p) phi[k] -= phi[k] / p;
    ll total = 0;
    for (int d = 1; d <= limit; ++d) total += phi[d] * (n / d) * (m / d);
    return total;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Coprime c(min(n, m));
    cout << c.pairs(n, m) << " " << gcdSum(n, m) << "\n";
}
