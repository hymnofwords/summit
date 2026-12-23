// Roads on some cheapest route, contest version.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = LLONG_MAX / 4;
int n, m;
vector<vector<pair<int, ll>>> adj;

vector<ll> run(int s) {
    vector<ll> d(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [x, v] = pq.top();
        pq.pop();
        if (x > d[v]) continue;
        for (auto [u, w] : adj[v])
            if (x + w < d[u]) {
                d[u] = x + w;
                pq.push({d[u], u});
            }
    }
    return d;
}

int main() {
    scanf("%d %d", &n, &m);
    adj.assign(n + 1, {});
    vector<array<ll, 3>> e(m);
    for (auto& x : e) {
        scanf("%lld %lld %lld", &x[0], &x[1], &x[2]);
        adj[x[0]].push_back({(int)x[1], x[2]});
        adj[x[1]].push_back({(int)x[0], x[2]});
    }
    // [region snippet]
    vector<ll> a = run(1), b = run(n);
    int ans = 0;
    for (auto [u, v, w] : e)
        if (a[n] < INF && (a[u] + w + b[v] == a[n] || a[v] + w + b[u] == a[n])) ++ans;
    // [endregion]
    printf("%d\n", ans);
}
