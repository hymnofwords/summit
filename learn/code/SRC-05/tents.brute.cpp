#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<long long> a(n);
    for (auto& v : a) scanf("%lld", &v);
    sort(a.begin(), a.end());
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {   // every way to choose which positions get a tent
        if (__builtin_popcount(mask) != k) continue;
        long long prev = -1, smallest = LLONG_MAX;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) {
            if (prev >= 0) smallest = min(smallest, a[i] - prev);
            prev = a[i];
        }
        best = max(best, smallest);
    }
    printf("%lld\n", best);
}
