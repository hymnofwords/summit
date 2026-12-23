#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// cheapest perfect matching of rows to columns in an n x n cost table: Hungarian method, O(n^3)
ll hungarian(const vector<vector<ll>>& c) {
    int n = c.size();
    vector<ll> u(n + 1), v(n + 1), low(n + 1);
    vector<int> row(n + 1), way(n + 1);
    for (int i = 1; i <= n; ++i) {
        row[0] = i;
        int j0 = 0;
        vector<char> used(n + 1, 0);
        low.assign(n + 1, LLONG_MAX);
        do {                                              // grow a tree of tight edges
            used[j0] = 1;
            int i0 = row[j0], j1 = 0;
            ll delta = LLONG_MAX;
            for (int j = 1; j <= n; ++j)
                if (!used[j]) {
                    ll slack = c[i0 - 1][j - 1] - u[i0] - v[j];
                    if (slack < low[j]) low[j] = slack, way[j] = j0;
                    if (low[j] < delta) delta = low[j], j1 = j;
                }
            for (int j = 0; j <= n; ++j)                  // shift prices so another edge becomes tight
                if (used[j]) u[row[j]] += delta, v[j] -= delta;
                else low[j] -= delta;
            j0 = j1;
        } while (row[j0] != 0);
        do {                                              // flip the augmenting path
            int j1 = way[j0];
            row[j0] = row[j1], j0 = j1;
        } while (j0);
    }
    return -v[0];
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<ll>> c(n, vector<ll>(n));
    for (auto& r : c)
        for (ll& x : r) cin >> x;
    cout << hungarian(c) << "\n";
}
