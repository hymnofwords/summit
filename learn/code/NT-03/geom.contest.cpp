// Geometric sums modulo any M, contest version: the recursive halving.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// [region snippet]
// S(n) = 1 + x + ... + x^{n-1}.  S(2k) = S(k) * (1 + x^k).  S(2k+1) = 1 + x * S(2k).
// Returns S(n) and, through xn, the power x^n (mod m).
ull geo(ull x, ull n, ull m, ull& xn) {
    if (n == 0) { xn = 1 % m; return 0; }
    if (n & 1) {
        ull s = geo(x, n - 1, m, xn);
        s = (1 + x * s) % m;
        xn = xn * x % m;
        return s;
    }
    ull xk, s = geo(x, n / 2, m, xk);
    xn = xk * xk % m;
    return s * ((1 + xk) % m) % m;
}
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ull x, n, m;
        scanf("%llu %llu %llu", &x, &n, &m);
        ull xn;
        printf("%llu\n", geo(x % m, n, m, xn));
    }
}
