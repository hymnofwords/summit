// Chain of boxes, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> p(n + 1);
    for (auto& x : p) scanf("%lld", &x);
    // [region snippet]
    vector<vector<long long>> f(n + 1, vector<long long>(n + 1, 0));
    for (int len = 2; len <= n; ++len)
        for (int l = 1; l + len - 1 <= n; ++l) {
            int r = l + len - 1;
            f[l][r] = LLONG_MAX;
            for (int k = l; k < r; ++k) f[l][r] = min(f[l][r], f[l][k] + f[k + 1][r] + p[l - 1] * p[k] * p[r]);
        }
    // [endregion]
    printf("%lld\n", f[1][n]);
}
