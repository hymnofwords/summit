// Friends of friends, contest version: a stamp array replaces the cleared table, so each node costs only its own work.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // [region snippet]
    vector<int> stamp(n + 1, 0);                          // stamp[w] == v means "w is blocked or already counted for v"
    for (int v = 1; v <= n; ++v) {
        stamp[v] = v;
        for (int w : adj[v]) stamp[w] = v;
        int count = 0;
        for (int middle : adj[v])
            for (int w : adj[middle])
                if (stamp[w] != v) { stamp[w] = v; ++count; }
        printf("%d%c", count, v < n ? ' ' : '\n');
    }
    // [endregion]
}
