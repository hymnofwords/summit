#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> out(n, 0);
    while (m--) { int u, v; cin >> u >> v; out[u - 1] |= 1 << (v - 1); }
    // can[mask][v]: the vertices of mask form one path ending at v
    vector<vector<char>> can(1 << n, vector<char>(n, 0));
    vector<char> one(1 << n, 0);
    for (int v = 0; v < n; ++v) can[1 << v][v] = 1;
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int v = 0; v < n; ++v) {
            if (!can[mask][v]) continue;
            one[mask] = 1;
            for (int w = 0; w < n; ++w)
                if ((out[v] >> w & 1) && !(mask >> w & 1)) can[mask | 1 << w][w] = 1;
        }
    vector<int> need(1 << n, n);
    need[0] = 0;
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int part = mask; part; part = (part - 1) & mask)
            if (one[part]) need[mask] = min(need[mask], need[mask ^ part] + 1);
    cout << need[(1 << n) - 1] << "\n";
}
