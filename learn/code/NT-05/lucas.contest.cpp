#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// C(n, k) mod p for a small prime p and huge n, k
long long binomialLucas(long long n, long long k, long long p) {
    if (k < 0 || k > n) return 0;
    vector<long long> f(p, 1), inv(p, 1);
    for (int i = 1; i < p; ++i) f[i] = f[i - 1] * i % p;
    auto power = [&](long long b, long long e) {
        long long r = 1;
        for (; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p;
        return r;
    };
    inv[p - 1] = power(f[p - 1], p - 2);
    for (int i = p - 1; i > 0; --i) inv[i - 1] = inv[i] * i % p;
    long long result = 1;
    while (n || k) {
        long long a = n % p, b = k % p;          // one base-p digit of each
        if (b > a) return 0;
        result = result * f[a] % p * inv[b] % p * inv[a - b] % p;
        n /= p;
        k /= p;
    }
    return result;
}
// [endregion]
int main() {
    long long n, k, p;
    cin >> n >> k >> p;
    cout << binomialLucas(n, k, p) << "\n";
}
