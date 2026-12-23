// Distances from the capital, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> dist(n + 1, -1), queue = {1};
    dist[1] = 0;
    for (size_t head = 0; head < queue.size(); ++head)
        for (int w : adj[queue[head]])
            if (dist[w] < 0) { dist[w] = dist[queue[head]] + 1; queue.push_back(w); }
    // [endregion]
    for (int v = 1; v <= n; ++v) printf("%d%c", dist[v], v < n ? ' ' : '\n');
}
