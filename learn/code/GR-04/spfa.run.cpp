#include <bits/stdc++.h>
using namespace std;
// Bellman-Ford (round after round over all roads, stop when nothing changes) against SPFA (queue of changed towns).
// Part 1: random graphs without negative cycles. Part 2: a path whose roads are listed from the far end.
struct R { int a, b; long long c; };
const long long INF = LLONG_MAX / 4;

pair<long long, long long> bellman(int n, const vector<R>& rs, vector<long long>& d) {            // (rounds, relaxation attempts)
    d.assign(n + 1, INF); d[1] = 0;
    long long rounds = 0, attempts = 0;
    for (;;) {
        bool ch = false; ++rounds;
        for (auto& r : rs) { ++attempts; if (d[r.a] < INF && d[r.a] + r.c < d[r.b]) { d[r.b] = d[r.a] + r.c; ch = true; } }
        if (!ch) break;
    }
    return {rounds, attempts};
}
long long spfa(int n, const vector<R>& rs, vector<long long>& d) {                              // relaxation attempts
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (auto& r : rs) adj[r.a].push_back({r.b, r.c});
    d.assign(n + 1, INF); d[1] = 0;
    vector<char> in(n + 1, 0); queue<int> q; q.push(1); in[1] = 1;
    long long attempts = 0;
    while (!q.empty()) {
        int v = q.front(); q.pop(); in[v] = 0;
        for (auto [u, c] : adj[v]) { ++attempts; if (d[v] + c < d[u]) { d[u] = d[v] + c; if (!in[u]) in[u] = 1, q.push(u); } }
    }
    return attempts;
}

int main() {
    mt19937_64 rng(13);
    printf("Part 1: random graphs, potentials make some roads negative but never a cycle. Averages over 200 graphs.\n\n| towns | roads | Bellman-Ford rounds | Bellman-Ford attempts | SPFA attempts | same answers |\n|---:|---:|---:|---:|---:|:---|\n");
    for (auto [n, m] : vector<pair<int, int>>{{100, 300}, {1000, 3000}, {1000, 20000}, {5000, 15000}}) {
        double rounds = 0, ba = 0, sa = 0; bool same = true;
        for (int t = 0; t < 200; ++t) {
            vector<int> p(n + 1); for (auto& x : p) x = (int)(rng() % 41) - 20;
            vector<R> rs;
            for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n; rs.push_back({a, b, (long long)(rng() % 20) + p[a] - p[b]}); }
            vector<long long> d1, d2;
            auto [r, a] = bellman(n, rs, d1); long long s = spfa(n, rs, d2);
            rounds += r; ba += a; sa += s; same &= d1 == d2;
        }
        printf("| %d | %d | %.1f | %.0f | %.0f | %s |\n", n, m, rounds / 200, ba / 200, sa / 200, same ? "yes" : "NO");
    }
    printf("\nPart 2: a path 1 > 2 > ... > n with every road costing 1, roads listed from the far end.\n\n| towns | Bellman-Ford rounds | Bellman-Ford attempts | SPFA attempts |\n|---:|---:|---:|---:|\n");
    for (int n : {10, 100, 1000}) {
        vector<R> rs; for (int v = n - 1; v >= 1; --v) rs.push_back({v, v + 1, 1});
        vector<long long> d1, d2; auto [r, a] = bellman(n, rs, d1); long long s = spfa(n, rs, d2);
        printf("| %d | %lld | %lld | %lld |\n", n, r, a, s);
    }
}
