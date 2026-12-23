#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> d(n, vector<int>(n, 1000));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        d[a][b] = d[b][a] = 1;
    }
    for (int m = 0; m < n; ++m) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) d[i][j] = min(d[i][j], d[i][m] + d[m][j]);
    for (int v = 0; v < n; ++v) {
        vector<int> c(n, 0);
        for (int u = 0; u < n; ++u) if (d[0][u] == d[0][v] + d[v][u]) ++c[d[v][u]];
        cout << max_element(c.begin(), c.end()) - c.begin() << " ";
    }
    ll p = 0;
    for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) p += d[i][j] == k;
    cout << "\n" << p << "\n";
}
