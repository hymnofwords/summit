// Euler's totient. Input: n (1 <= n). Output: phi(n), then phi(1) + ... + phi(n).
#include <iostream>
#include <vector>
using namespace std;
// [region one]
// phi(n) by trial division: start with n and remove a 1/p share for every prime p of n.
long long phiOne(long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;
        while (n % p == 0) n /= p;
        result -= result / p;            // divide first: always exact
    }
    if (n > 1) result -= result / n;     // one large prime may remain
    return result;
}
// [endregion]
// [region all]
// phi[v] for every v <= n, built along the linear sieve.
vector<int> phiAll(int n) {
    vector<int> phi(n + 1, 0), primes;
    vector<bool> composite(n + 1, false);
    if (n >= 1) phi[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!composite[i]) { primes.push_back(i); phi[i] = i - 1; }
        for (int p : primes) {
            if ((long long)p * i > n) break;
            composite[p * i] = true;
            if (i % p == 0) {                 // p already divides i
                phi[p * i] = phi[i] * p;
                break;
            }
            phi[p * i] = phi[i] * (p - 1);    // p is new: multiply the two values
        }
    }
    return phi;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> phi = phiAll(n);
    long long sum = 0;
    for (int v = 1; v <= n; ++v) sum += phi[v];
    cout << phiOne(n) << ' ' << sum << "\n";
}
