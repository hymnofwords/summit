#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// shortest path from 0 to n-1 where one edge may be travelled for free; state = (vertex, used)
ll freeOne(int n, const vector<vector<pair<int, ll>>>& g) {
    vector<array<ll, 2>> d(n, {LLONG_MAX, LLONG_MAX});
    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>, greater<>> q;
    d[0][0] = 0, q.push({0, 0, 0});
    while (!q.empty()) {
        auto [dist, v, used] = q.top();
        q.pop();
        if (dist > d[v][used]) continue;
        for (auto [to, w] : g[v]) {
            if (dist + w < d[to][used]) d[to][used] = dist + w, q.push({dist + w, to, used});
            if (!used && dist < d[to][1]) d[to][1] = dist, q.push({dist, to, 1});   // spend the ticket
        }
    }
    ll best = min(d[n - 1][0], d[n - 1][1]);
    return best == LLONG_MAX ? -1 : best;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, ll>>> g(n);
    while (m--) {
        int a, b;
        ll w;
        cin >> a >> b >> w;
        g[a].push_back({b, w});
    }
    cout << freeOne(n, g) << "\n";
}
