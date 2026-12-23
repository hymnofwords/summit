// Richest plot, contest version: prefix sums down the columns, and the best stretch as "prefix minus the smallest earlier prefix".
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<ll>> down(n + 1, vector<ll>(m, 0));     // down[i][c] = column c summed over rows 0..i-1
    for (int i = 1; i <= n; ++i)
        for (int c = 0; c < m; ++c) { ll x; scanf("%lld", &x); down[i][c] = down[i - 1][c] + x; }
    // [region snippet]
    ll best = LLONG_MIN;
    for (int top = 0; top < n; ++top)
        for (int bottom = top + 1; bottom <= n; ++bottom) {
            ll prefix = 0, smallest = 0;                  // prefix sum along the columns, and the smallest one before the current column
            for (int c = 0; c < m; ++c) {
                prefix += down[bottom][c] - down[top][c];
                best = max(best, prefix - smallest);
                smallest = min(smallest, prefix);
            }
        }
    // [endregion]
    printf("%lld\n", best);
}
