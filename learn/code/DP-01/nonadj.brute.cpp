#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (mask & (mask >> 1)) continue;                  // two neighbours chosen
        long long s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) s += a[i];
        best = max(best, s);
    }
    printf("%lld\n", best);
}
