// Ring of piles, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> p(2 * n + 1, 0);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    for (int i = 0; i < 2 * n; ++i) p[i + 1] = p[i] + a[i % n];
    // [region snippet]
    vector<vector<long long>> f(2 * n, vector<long long>(2 * n, 0));
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= 2 * n; ++l) {
            int r = l + len - 1;
            long long best = LLONG_MAX;
            for (int k = l; k < r; ++k) best = min(best, f[l][k] + f[k + 1][r]);
            f[l][r] = best + p[r + 1] - p[l];
        }
    long long ans = LLONG_MAX;
    for (int s = 0; s < n; ++s) ans = min(ans, f[s][s + n - 1]);
    // [endregion]
    printf("%lld\n", ans);
}
