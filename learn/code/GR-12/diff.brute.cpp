#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    const ll INF = LLONG_MAX / 4;
    vector<vector<ll>> d(n + 1, vector<ll>(n + 1, INF));
    for (int i = 0; i <= n; ++i) d[i][i] = 0, d[n][i] = 0;
    while (m--) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        d[a][b] = min(d[a][b], c);
    }
    for (int k = 0; k <= n; ++k)
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= n; ++j)
                if (d[i][k] < INF && d[k][j] < INF) d[i][j] = max(-INF, min(d[i][j], d[i][k] + d[k][j]));
    for (int i = 0; i <= n; ++i)
        if (d[i][i] < 0) {
            cout << "NO\n";
            return 0;
        }
    cout << "YES\n";
    for (int i = 0; i < n; ++i) cout << d[n][i] << " ";
    cout << "\n";
}
