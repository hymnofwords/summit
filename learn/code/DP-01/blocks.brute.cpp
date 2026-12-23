#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {      // bit i set = cut between numbers i and i + 1
        if (__builtin_popcount(mask) != k - 1) continue;
        long long total = 0, block = 0;
        for (int i = 0; i < n; ++i) {
            block += a[i];
            if (i == n - 1 || (mask >> i & 1)) { total += block * block; block = 0; }
        }
        best = min(best, total);
    }
    printf("%lld\n", best);
}
