// Lightest worst toll, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        scanf("%d %d %lld", &u, &v, &w);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    // [region snippet]
    const long long INF = LLONG_MAX;
    vector<long long> d(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    d[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [x, v] = pq.top();
        pq.pop();
        if (x > d[v]) continue;
        for (auto [u, w] : adj[v]) {
            long long s = max(x, w);
            if (s < d[u]) d[u] = s, pq.push({s, u});
        }
    }
    // [endregion]
    printf("%lld\n", d[n] == INF ? -1 : d[n]);
}
