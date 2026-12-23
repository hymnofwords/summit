#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Road { int to; ll w; int colour; };                        // colours 0, 1, 2
// cheapest route in which no two roads in a row have the same colour
ll alternating(const vector<vector<Road>>& g, int s, int t) {
    int n = g.size();
    vector<array<ll, 4>> dist(n);                               // index 3: no road taken yet
    for (auto& a : dist) a.fill(LLONG_MAX);
    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>, greater<>> pq;
    dist[s][3] = 0;
    pq.push({0, s, 3});
    while (!pq.empty()) {
        auto [d, v, last] = pq.top();
        pq.pop();
        if (d != dist[v][last]) continue;
        if (v == t) return d;
        for (auto [to, w, c] : g[v])
            if (c != last && d + w < dist[to][c]) {
                dist[to][c] = d + w;
                pq.push({d + w, to, c});
            }
    }
    return -1;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<Road>> g(n);
    while (m--) {
        int u, v, c;
        ll w;
        cin >> u >> v >> w >> c;
        g[u].push_back({v, w, c});
    }
    cout << alternating(g, 0, n - 1) << "\n";
}
