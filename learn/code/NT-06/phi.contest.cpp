#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// prefix[i] = phi(1) + ... + phi(i), by a linear sieve
vector<ll> phiPrefix(int n) {
    vector<int> phi(n + 1, 0), primes;
    vector<ll> prefix(n + 1, 0);
    phi[1] = 1;
    prefix[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!phi[i]) primes.push_back(i), phi[i] = i - 1;        // never written: i is prime
        for (int p : primes) {
            if ((ll)i * p > n) break;
            if (i % p == 0) {
                phi[i * p] = phi[i] * p;                         // p already divides i
                break;
            }
            phi[i * p] = phi[i] * (p - 1);
        }
        prefix[i] = prefix[i - 1] + phi[i];
    }
    return prefix;
}
// [endregion]
int main() {
    int q;
    cin >> q;
    vector<int> ask(q);
    for (int& x : ask) cin >> x;
    auto prefix = phiPrefix(max(1, *max_element(ask.begin(), ask.end())));
    for (int x : ask) cout << prefix[x] << "\n";
}
