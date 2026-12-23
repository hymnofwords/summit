// Harmonic sum modulo a prime, contest version: all inverses 1..n in one linear pass.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long p, n;
    scanf("%lld %lld", &p, &n);
    // [region snippet]
    vector<long long> inv(n + 2, 0);
    inv[1] = 1;
    long long sum = 1 % p;
    for (long long i = 2; i <= n; ++i) {
        // p = (p / i) * i + (p % i)  =>  0 = (p / i) * i + (p % i) (mod p)  =>  inv(i) = -(p / i) * inv(p % i)
        inv[i] = (p - (p / i) * inv[p % i] % p) % p;
        sum = (sum + inv[i]) % p;
    }
    // [endregion]
    printf("%lld\n", sum);
}
