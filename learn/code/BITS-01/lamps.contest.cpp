#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> L(m), R(m);
    vector<ull> X(m);
    for (int k = 0; k < m; ++k) scanf("%d %d %llu", &L[k], &R[k], &X[k]);
    vector<ull> val(n + 1, 0);
    for (int b = 0; b < 30; ++b) {                              // one counting difference array per bit
        vector<int> d(n + 2, 0);
        for (int k = 0; k < m; ++k)
            if ((X[k] >> b) & 1) { ++d[L[k]]; --d[R[k] + 1]; }
        int cover = 0;
        for (int i = 1; i <= n; ++i) {
            cover += d[i];
            if (cover & 1) val[i] |= 1ULL << b;                  // odd cover count = bit is on
        }
    }
    ull all = 0, sum = 0, mx = 0;
    for (int i = 1; i <= n; ++i) { all ^= val[i]; sum += val[i]; mx = max(mx, val[i]); }
    printf("%llu %llu %llu\n", all, sum, mx);
}
