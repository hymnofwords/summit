#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) { int a, b; cin >> a >> b; g[a].push_back(b); g[b].push_back(a); }
    // [region snippet]
    vector<vector<int>> up(17, vector<int>(n + 1, 0));
    vector<int> order = {1};
    for (size_t i = 0; i < order.size(); ++i)
        for (int to : g[order[i]])
            if (to != up[0][order[i]]) up[0][to] = order[i], order.push_back(to);
    for (int j = 1; j < 17; ++j)                   // all jumps of length 2^(j-1) first
        for (int v = 1; v <= n; ++v) up[j][v] = up[j - 1][up[j - 1][v]];
    // [endregion]
    int q; cin >> q;
    while (q--) { int v, j; cin >> v >> j; cout << (up[j][v] ? up[j][v] : -1) << "\n"; }
}
