// Tray game, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    vector<vector<long long>> d(n + 3, vector<long long>(n + 3, 0));   // d[l][r + 1]; empty pieces stay 0
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            long long b = max(a[l] - d[l + 1][r + 1], a[r] - d[l][r]);
            if (len >= 2) b = max({b, a[l] + a[l + 1] - d[l + 2][r + 1], a[r] + a[r - 1] - d[l][r - 1]});
            d[l][r + 1] = b;
        }
    // [endregion]
    printf("%lld\n", d[0][n]);
}
