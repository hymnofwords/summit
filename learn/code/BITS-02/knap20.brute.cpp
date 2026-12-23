#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long W;
    scanf("%d %lld", &n, &W);
    vector<long long> w(n), v(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &w[i], &v[i]);
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sw = 0, sv = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { sw += w[i]; sv += v[i]; }
        if (sw <= W) best = max(best, sv);
    }
    printf("%lld\n", best);
}
