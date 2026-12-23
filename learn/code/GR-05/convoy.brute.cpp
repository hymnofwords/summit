// Brute force: try every limit D from 0 up to the dearest road, flood-filling with the roads of cost at most D.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<array<int, 3>> e(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    vector<pair<int, int>> q(k);
    for (auto& [x, y] : q) cin >> x >> y;
    for (int D = 0; D <= 20; ++D) {
        vector<vector<bool>> reach(n + 1, vector<bool>(n + 1, false));
        for (int v = 1; v <= n; ++v) reach[v][v] = true;
        for (auto [a, b, w] : e)
            if (w <= D) reach[a][b] = reach[b][a] = true;
        for (int t = 1; t <= n; ++t)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    if (reach[i][t] && reach[t][j]) reach[i][j] = true;
        bool ok = true;
        for (auto [x, y] : q) ok = ok && reach[x][y];
        if (ok) {
            cout << D << "\n";
            return 0;
        }
    }
    cout << -1 << "\n";
}
