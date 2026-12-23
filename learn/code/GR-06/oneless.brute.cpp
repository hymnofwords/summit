// Brute force: delete each requirement in turn (and none) and test for a cycle with a transitive closure.
#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<pair<int, int>> e;
bool acyclicWithout(int skip) {
    vector<vector<bool>> r(n + 1, vector<bool>(n + 1, false));
    for (int i = 0; i < m; ++i)
        if (i != skip) r[e[i].first][e[i].second] = true;
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                if (r[i][k] && r[k][j]) r[i][j] = true;
    for (int v = 1; v <= n; ++v)
        if (r[v][v]) return false;
    return true;
}
int main() {
    cin >> n >> m;
    e.resize(m);
    for (auto& [a, b] : e) cin >> a >> b;
    bool ok = acyclicWithout(-1);
    for (int i = 0; i < m && !ok; ++i) ok = acyclicWithout(i);
    cout << (ok ? "YES" : "NO") << "\n";
}
