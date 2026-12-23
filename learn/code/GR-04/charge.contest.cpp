// Fuel stops, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, C;
    scanf("%d %d %d", &n, &m, &C);
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &p[i]);
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, l;
        scanf("%d %d %d", &u, &v, &l);
        adj[u].push_back({v, l});
        adj[v].push_back({u, l});
    }
    // [region snippet]
    vector<long long> dist((n + 1) * (C + 1), LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[1 * (C + 1) + 0] = 0;
    pq.push({0, 1 * (C + 1)});
    long long ans = -1;
    while (!pq.empty()) {
        auto [d, s] = pq.top();
        pq.pop();
        if (d > dist[s]) continue;
        int v = s / (C + 1), f = s % (C + 1);
        if (v == n) { ans = d; break; }
        if (f < C && d + p[v] < dist[s + 1]) {
            dist[s + 1] = d + p[v];
            pq.push({dist[s + 1], s + 1});
        }
        for (auto [u, l] : adj[v])
            if (l <= f && d < dist[u * (C + 1) + f - l]) {
                dist[u * (C + 1) + f - l] = d;
                pq.push({d, u * (C + 1) + f - l});
            }
    }
    // [endregion]
    printf("%lld\n", ans);
}
