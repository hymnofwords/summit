// Brute force: try every new road between the two trees and measure the longest path with all-pairs distances.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> e;
    for (int i = 0; i + 2 < n; ++i) {
        int a, b;
        cin >> a >> b;
        e.push_back({a, b});
    }
    vector<int> comp(n + 1, 0);
    for (int c = 1, v = 1; v <= n; ++v) {                   // label the two trees by repeated relaxation
        if (comp[v]) continue;
        comp[v] = c;
        for (bool ch = true; ch;) {
            ch = false;
            for (auto [a, b] : e) {
                if (comp[a] == c && !comp[b]) comp[b] = c, ch = true;
                if (comp[b] == c && !comp[a]) comp[a] = c, ch = true;
            }
        }
        ++c;
    }
    int best = INT_MAX;
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v) {
            if (comp[u] == comp[v]) continue;
            const int INF = 1000;
            vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
            for (int i = 1; i <= n; ++i) d[i][i] = 0;
            for (auto [a, b] : e) d[a][b] = d[b][a] = 1;
            d[u][v] = d[v][u] = 1;
            for (int k = 1; k <= n; ++k)
                for (int i = 1; i <= n; ++i)
                    for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            int diam = 0;
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j) diam = max(diam, d[i][j]);
            best = min(best, diam);
        }
    cout << best << "\n";
}
