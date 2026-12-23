#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, a, b;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) { cin >> a >> b; adj[a].push_back(b); adj[b].push_back(a); }
    vector<int> parent(n + 1, 0), order{1};
    for (size_t i = 0; i < order.size(); ++i)
        for (int u : adj[order[i]]) if (u != parent[order[i]]) { parent[u] = order[i]; order.push_back(u); }
    for (int v = 2; v <= n; ++v) cout << parent[v] << " ";
    cout << "ok\n";
}
