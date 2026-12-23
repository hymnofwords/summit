#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Cell reads needed to answer random rectangle queries on a 1000 x 1000 grid: adding the cells up against four table lookups.
int main() {
    mt19937_64 rng(77);
    int n = 1000, m = 1000;
    vector<vector<ll>> g(n, vector<ll>(m));
    for (auto& row : g) for (auto& x : row) x = (ll)(rng() % 21) - 10;
    vector<vector<ll>> pre(n + 1, vector<ll>(m + 1, 0));
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + g[i - 1][j - 1];
    printf("| queries | cells read by adding them up | table lookups with `pre` | answers agree |\n|---:|---:|---:|---|\n");
    for (int q : {10, 100, 1000}) {
        ll reads = 0, lookups = 0;
        bool same = true;
        for (int t = 0; t < q; ++t) {
            int r1 = rng() % n, r2 = rng() % n, c1 = rng() % m, c2 = rng() % m;
            if (r1 > r2) swap(r1, r2);
            if (c1 > c2) swap(c1, c2);
            ll direct = 0;
            for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) { direct += g[i][j]; ++reads; }
            ll fast = pre[r2 + 1][c2 + 1] - pre[r1][c2 + 1] - pre[r2 + 1][c1] + pre[r1][c1];
            lookups += 4;
            same = same && direct == fast;
        }
        printf("| %d | %lld | %lld | %s |\n", q, reads, lookups, same ? "yes" : "NO");
    }
    printf("\nBuilding `pre` once reads each of the %d cells once.\n", n * m);
}
