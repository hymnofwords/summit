#include <bits/stdc++.h>
using namespace std;
// [region snippet]
struct Sieve {
    vector<int> low, phi, mu, divisors, expo, primes;
    Sieve(int n) : low(n + 1), phi(n + 1), mu(n + 1), divisors(n + 1), expo(n + 1) {
        phi[1] = mu[1] = divisors[1] = 1;
        for (int i = 2; i <= n; ++i) {
            if (!low[i]) {                        // i is prime
                low[i] = i;
                primes.push_back(i);
                phi[i] = i - 1; mu[i] = -1; divisors[i] = 2; expo[i] = 1;
            }
            for (int p : primes) {
                long long v = 1LL * p * i;
                if (p > low[i] || v > n) break;
                low[v] = p;
                if (p == low[i]) {                // p already divides i
                    phi[v] = phi[i] * p;
                    mu[v] = 0;
                    expo[v] = expo[i] + 1;
                    divisors[v] = divisors[i] / (expo[i] + 1) * (expo[v] + 1);
                    break;
                }
                phi[v] = phi[i] * (p - 1);        // new prime: multiply
                mu[v] = -mu[i];
                expo[v] = 1;
                divisors[v] = divisors[i] * 2;
            }
        }
    }
};
// [endregion]
int main() {
    int n;
    cin >> n;
    Sieve s(n);
    for (int i = 1; i <= n; ++i) cout << s.phi[i] << " " << s.mu[i] << " " << s.divisors[i] << "\n";
}
