// Bus timetable, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<array<long long, 3>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long s, e;
        scanf("%d %d %lld %lld", &a, &b, &s, &e);
        adj[a].push_back({b, s, e});
    }
    // [region snippet]
    const long long INF = LLONG_MAX;
    vector<long long> best(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    best[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [t, v] = pq.top();
        pq.pop();
        if (t > best[v]) continue;
        for (auto [u, s, e] : adj[v])
            if (s >= t && e < best[u]) best[u] = e, pq.push({e, (int)u});
    }
    // [endregion]
    printf("%lld\n", best[n] == INF ? -1 : best[n]);
}
