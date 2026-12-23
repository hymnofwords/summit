// Second-best price, contest version.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        ll w;
        scanf("%d %d %lld", &u, &v, &w);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    // [region snippet]
    const ll INF = LLONG_MAX / 4;
    vector<ll> a(n + 1, INF), b(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    a[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (d != a[v] && d != b[v]) continue;
        for (auto [u, w] : adj[v]) {
            ll nd = d + w;
            if (nd < a[u]) b[u] = a[u], a[u] = nd, pq.push({nd, u});
            else if (nd > a[u] && nd < b[u]) b[u] = nd, pq.push({nd, u});
        }
    }
    // [endregion]
    printf("%lld\n", b[n] >= INF ? -1 : b[n]);
}
