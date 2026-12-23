#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long D;
    scanf("%d %lld", &n, &D);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    int best = 0;
    for (int l = 0; l < n; ++l) {
        long long lo = a[l], hi = a[l];
        for (int r = l; r < n; ++r) {            // grow the segment, tracking its extremes; stop when too wide
            lo = min(lo, a[r]);
            hi = max(hi, a[r]);
            if (hi - lo > D) break;
            best = max(best, r - l + 1);
        }
    }
    printf("%d\n", best);
}
