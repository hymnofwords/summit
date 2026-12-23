#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        long long v = -1;                                          // all ones
        for (int i = 0; i < n; ++i) if (mask >> i & 1) v &= a[i];
        best = max(best, v);
    }
    printf("%lld\n", best);
}
