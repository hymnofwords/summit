// Quiet plots, contest version: sort the prefix balances of each squashed row.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto& row : a) for (auto& x : row) scanf("%lld", &x);
    // [region snippet]
    ll count = 0;
    vector<ll> col(m), pre(m + 1);
    for (int top = 0; top < n; ++top) {
        fill(col.begin(), col.end(), 0);
        for (int bottom = top; bottom < n; ++bottom) {
            for (int c = 0; c < m; ++c) col[c] += a[bottom][c];
            pre[0] = 0;
            for (int c = 0; c < m; ++c) pre[c + 1] = pre[c] + col[c];
            sort(pre.begin(), pre.end());
            for (int i = 0, j; i <= m; i = j) {
                j = i;
                while (j <= m && pre[j] == pre[i]) ++j;
                count += (ll)(j - i) * (j - i - 1) / 2;
            }
        }
    }
    // [endregion]
    printf("%lld\n", count);
}
