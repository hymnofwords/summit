// Brute force: for every prefix, test for a cycle with a transitive closure.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    for (int k = 1; k <= m; ++k) {
        vector<vector<bool>> r(n + 1, vector<bool>(n + 1, false));
        for (int i = 0; i < k; ++i) r[e[i].first][e[i].second] = true;
        for (int x = 1; x <= n; ++x)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    if (r[i][x] && r[x][j]) r[i][j] = true;
        for (int v = 1; v <= n; ++v)
            if (r[v][v]) {
                cout << k << "\n";
                return 0;
            }
    }
    cout << -1 << "\n";
}
