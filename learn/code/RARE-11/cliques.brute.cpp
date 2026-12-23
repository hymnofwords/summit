#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n, vector<int>(n, 0));
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a][b] = g[b][a] = 1;
    }
    vector<int> block(n, 0);
    ll count = 0;
    function<void(int, int)> go = [&](int v, int used) {
        if (v == n) { ++count; return; }
        for (int b = 0; b <= used; ++b) {
            bool ok = true;
            for (int u = 0; u < v; ++u)
                if (block[u] == b && !g[u][v]) ok = false;
            if (ok) block[v] = b, go(v + 1, max(used, b + 1));
        }
    };
    go(0, 0);
    cout << count % MOD << "\n";
}
