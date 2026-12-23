// Polynomial value modulo M, contest version: reduce the coefficients once, keep a running power of x.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long M;
    int n, q;
    scanf("%lld %d %d", &M, &n, &q);
    vector<long long> c(n);
    for (auto& v : c) { scanf("%lld", &v); v %= M; if (v < 0) v += M; }
    while (q--) {
        long long x;
        scanf("%lld", &x);
        // [region snippet]
        x %= M;
        if (x < 0) x += M;
        long long power = 1 % M, value = 0;               // power = x^i mod M
        for (int i = 0; i < n; ++i) {
            value = (value + c[i] * power) % M;
            power = power * x % M;
        }
        // [endregion]
        printf("%lld\n", value);
    }
}
