// Range sums modulo 10^9+7, contest version: compare-and-fix instead of a second %.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    const long long MOD = 1000000007;
    vector<long long> P(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long x;
        scanf("%lld", &x);
        P[i] = P[i - 1] + x % MOD;
        if (P[i] >= MOD) P[i] -= MOD;
    }
    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        long long ans = P[r] - P[l - 1];
        if (ans < 0) ans += MOD;
        printf("%lld\n", ans);
    }
    // [endregion]
}
