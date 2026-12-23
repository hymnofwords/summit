#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
u64 mulmod(u64 a, u64 b, u64 m) { return (u128)a * b % m; }
u64 powmod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    for (a %= m; e; e >>= 1, a = mulmod(a, a, m))
        if (e & 1) r = mulmod(r, a, m);
    return r;
}
// smallest primitive root of a prime p
u64 primitiveRoot(u64 p) {
    if (p == 2) return 1;
    vector<u64> primes;
    u64 m = p - 1;
    for (u64 d = 2; d * d <= m; ++d)
        if (m % d == 0) {
            primes.push_back(d);
            while (m % d == 0) m /= d;
        }
    if (m > 1) primes.push_back(m);
    for (u64 g = 2;; ++g) {
        bool ok = true;
        for (u64 q : primes) ok &= powmod(g, (p - 1) / q, p) != 1;   // order must not divide (p - 1) / q
        if (ok) return g;
    }
}
// [endregion]
int main() {
    u64 p;
    cin >> p;
    cout << primitiveRoot(p) << "\n";
}
