#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<bool>> adj(n, vector<bool>(n));
    while (m--) { int a, b; cin >> a >> b; adj[a - 1][b - 1] = adj[b - 1][a - 1] = true; }
    int best = 0;
    for (int s = 0; s < (1 << n); ++s) {
        bool ok = true;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (s >> i & 1 && s >> j & 1 && !adj[i][j]) ok = false;
        if (ok) best = max(best, __builtin_popcount(s));
    }
    cout << best << "\n";
}
