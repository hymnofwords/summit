// Wells and villages, contest version: one extra node 0 joined to every well, then an ordinary search from node 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    long long d;
    scanf("%d %d %d %lld", &n, &m, &k, &d);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < k; ++i) { int x; scanf("%d", &x); adj[0].push_back(x); }
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> dist(n + 1, -1), q = {0};                     // node 0 is a super source: one step from every well
    dist[0] = 0;
    for (size_t head = 0; head < q.size(); ++head)
        for (int w : adj[q[head]])
            if (dist[w] < 0) dist[w] = dist[q[head]] + 1, q.push_back(w);
    int answer = 0;
    for (int v = 1; v <= n; ++v)
        if (dist[v] >= 1 && dist[v] - 1 <= d) ++answer;       // distances are one larger than the true ones
    // [endregion]
    printf("%d\n", answer);
}
