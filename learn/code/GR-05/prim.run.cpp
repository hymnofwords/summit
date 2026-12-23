#include <bits/stdc++.h>
using namespace std;
// Work done by Prim with a lazy heap, compared with the n * n steps of the dense version.
int main() {
    mt19937_64 rng(20270402);
    printf("| towns | roads | heap pushes | pops of outdated entries | heap work, pushes x log2(pushes) | dense Prim steps (n x n) |\n|---:|---:|---:|---:|---:|---:|\n");
    for (int n : {1000, 3000})
        for (int factor : {2, 10, 100, 500}) {
            long long m = (long long)n * factor;
            if (m > (long long)n * (n - 1) / 2) continue;
            vector<vector<pair<int, int>>> adj(n + 1);
            for (int v = 2; v <= n; ++v) {
                int u = 1 + rng() % (v - 1), w = rng() % 1000000;
                adj[v].push_back({u, w}), adj[u].push_back({v, w});
            }
            for (long long i = n - 1; i < m; ++i) {
                int a = 1 + rng() % n, b = 1 + rng() % n, w = rng() % 1000000;
                if (a == b) continue;
                adj[a].push_back({b, w}), adj[b].push_back({a, w});
            }
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
            vector<char> in(n + 1, 0);
            long long pushes = 1, stale = 0;
            pq.push({0, 1});
            while (!pq.empty()) {
                int v = pq.top().second;
                pq.pop();
                if (in[v]) { ++stale; continue; }
                in[v] = 1;
                for (auto [u, w] : adj[v])
                    if (!in[u]) pq.push({w, u}), ++pushes;
            }
            printf("| %d | %lld | %lld | %lld | %lld | %lld |\n", n, m, pushes, stale, (long long)(pushes * log2((double)pushes)), (long long)n * n);
        }
}
