// Best block, contest version: one flat array, and the block sum from column sums sliding along each row of blocks.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto& row : a) for (auto& x : row) scanf("%lld", &x);
    // [region snippet]
    // Another route: for every top row t, add up the k rows below it column by column, then slide a window of width k.
    ll best = LLONG_MIN;
    vector<ll> col(m);
    for (int t = 0; t + k <= n; ++t) {
        fill(col.begin(), col.end(), 0);
        for (int r = t; r < t + k; ++r)
            for (int c = 0; c < m; ++c) col[c] += a[r][c];
        ll window = 0;
        for (int c = 0; c < m; ++c) {
            window += col[c];
            if (c >= k) window -= col[c - k];
            if (c >= k - 1) best = max(best, window);
        }
    }
    // [endregion]
    printf("%lld\n", best);
}
