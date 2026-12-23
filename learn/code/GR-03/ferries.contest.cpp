// Free and paid ferries, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        adj[a].push_back({b, c});
    }
    // [region snippet]
    vector<long long> dist(n + 1, LLONG_MAX);
    deque<int> dq = {1};
    dist[1] = 0;
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        for (auto [u, c] : adj[v])
            if (dist[v] + c < dist[u]) {
                dist[u] = dist[v] + c;
                if (c) dq.push_back(u); else dq.push_front(u);
            }
    }
    // [endregion]
    printf("%lld\n", dist[n] == LLONG_MAX ? -1 : dist[n]);
}
