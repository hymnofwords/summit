#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region girth]
// length of the shortest cycle in an undirected graph without double cables, or -1
int girth(const vector<vector<int>>& adj) {
    int n = (int)adj.size(), best = INT_MAX;
    for (int s = 0; s < n; ++s) {
        vector<int> dist(n, -1), from(n, -1);
        queue<int> q;
        q.push(s), dist[s] = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int u : adj[v]) {
                if (dist[u] < 0) dist[u] = dist[v] + 1, from[u] = v, q.push(u);
                else if (from[v] != u) best = min(best, dist[v] + dist[u] + 1);
            }
        }
    }
    return best == INT_MAX ? -1 : best;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    cout << girth(adj) << "\n";
}
