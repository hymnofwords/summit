#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<pair<int, int>> e;
bool connectedWithout(int skip) {
    vector<vector<int>> r(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i) r[i][i] = 1;
    for (int i = 0; i < m; ++i) if (i != skip) r[e[i].first][e[i].second] = r[e[i].second][e[i].first] = 1;
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) if (r[i][k] && r[k][j]) r[i][j] = 1;
    for (int j = 1; j <= n; ++j) if (!r[1][j]) return false;
    return true;
}
int main() {
    scanf("%d %d", &n, &m);
    e.resize(m);
    for (auto& p : e) scanf("%d %d", &p.first, &p.second);
    bool ok = connectedWithout(-1);                  // a tree is connected and every edge is a bridge
    for (int i = 0; i < m && ok; ++i) if (connectedWithout(i)) ok = false;
    puts(ok ? "YES" : "NO");
}
