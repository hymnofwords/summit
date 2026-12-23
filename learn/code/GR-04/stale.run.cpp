#include <bits/stdc++.h>
using namespace std;
// How many heap entries does a lazy Dijkstra push, and how many of them are stale when they come out?
// Random graphs with distinct large weights (many improvements) and with equal weights (almost none).
int main() {
    mt19937_64 rng(8);
    const long long INF = LLONG_MAX / 4;
    printf("| towns | roads | weights | heap pushes | stale pops | pushes per town | largest heap size |\n|---:|---:|:---|---:|---:|---:|---:|\n");
    for (auto [n, m] : vector<pair<int, int>>{{1000, 3000}, {1000, 10000}, {100000, 300000}, {100000, 1000000}}) {
        for (int mode = 0; mode < 2; ++mode) {
            vector<vector<pair<int, long long>>> adj(n + 1);
            for (int i = 0; i < m; ++i) {
                int a = 1 + rng() % n, b = 1 + rng() % n; long long w = mode == 0 ? 1 + rng() % 1000000 : 7;
                adj[a].push_back({b, w}); adj[b].push_back({a, w});
            }
            vector<long long> d(n + 1, INF);
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
            long long pushes = 1, stale = 0; size_t most = 1;
            d[1] = 0; pq.push({0, 1});
            while (!pq.empty()) {
                most = max(most, pq.size());
                auto [x, v] = pq.top(); pq.pop();
                if (x > d[v]) { ++stale; continue; }
                for (auto [u, w] : adj[v]) if (x + w < d[u]) { d[u] = x + w; pq.push({d[u], u}); ++pushes; }
            }
            printf("| %d | %d | %s | %lld | %lld | %.2f | %zu |\n", n, m, mode == 0 ? "random up to 10^6" : "all equal", pushes, stale, (double)pushes / n, most);
        }
    }
}
