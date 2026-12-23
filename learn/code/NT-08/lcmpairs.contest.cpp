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
bool isPrime(u64 n) {                                           // deterministic for every 64-bit n
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while (d % 2 == 0) d /= 2, ++s;
    for (u64 a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        u64 x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 1; i < s && composite; ++i) {
            x = mulmod(x, x, n);
            if (x == n - 1) composite = false;
        }
        if (composite) return false;                            // a proves n composite
    }
    return true;
}
u64 findFactor(u64 n) {                                          // n composite: returns a proper divisor
    if (n % 2 == 0) return 2;
    for (u64 c = 1;; ++c) {
        auto f = [&](u64 x) { return (mulmod(x, x, n) + c) % n; };
        u64 x = 2, y = 2, g = 1;
        while (g == 1) {
            x = f(x);
            y = f(f(y));                                        // Floyd: y moves twice as fast
            g = gcd(x > y ? x - y : y - x, n);
        }
        if (g != n) return g;                                   // otherwise try another constant
    }
}
void factorise(u64 n, vector<u64>& out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    u64 d = findFactor(n);
    factorise(d, out);
    factorise(n / d, out);
}
// unordered pairs {x, y} with lcm(x, y) = n
u64 lcmPairs(u64 n) {
    vector<u64> primes;
    factorise(n, primes);
    map<u64, int> exponent;
    for (u64 p : primes) ++exponent[p];
    u64 ordered = 1;
    for (auto [p, e] : exponent) ordered *= 2 * e + 1;   // one side must reach e, the other 0..e
    return (ordered + 1) / 2;                            // only (n, n) is its own mirror image
}
// [endregion]
int main() {
    u64 n;
    cin >> n;
    cout << lcmPairs(n) << "\n";
}
