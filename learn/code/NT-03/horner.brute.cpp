#include <bits/stdc++.h>
using namespace std;
typedef __int128 L;
L mod(L v, L M) { v %= M; return v < 0 ? v + M : v; }
int main() {
    long long M;
    int n, q;
    scanf("%lld %d %d", &M, &n, &q);
    vector<long long> c(n);
    for (auto& v : c) scanf("%lld", &v);
    while (q--) {
        long long x;
        scanf("%lld", &x);
        L total = 0;
        for (int i = 0; i < n; ++i) {
            L term = mod(c[i], M);                         // c_i * x^i, built by repeated multiplication
            for (int j = 0; j < i; ++j) term = mod(term * mod(x, M), M);
            total = mod(total + term, M);
        }
        printf("%lld\n", (long long)total);
    }
}
