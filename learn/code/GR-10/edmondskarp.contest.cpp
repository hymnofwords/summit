#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// shortest augmenting path each time (breadth first search in the residual graph)
ll edmondsKarp(int n, const vector<array<int, 3>>& edges, int s, int t) {
    vector<vector<ll>> room(n, vector<ll>(n, 0));             // remaining capacity between every pair
    for (auto [u, v, c] : edges)
        if (u != v) room[u][v] += c;
    ll total = 0;
    while (true) {
        vector<int> from(n, -1);
        queue<int> q;
        from[s] = s;
        q.push(s);
        while (!q.empty() && from[t] < 0) {
            int x = q.front();
            q.pop();
            for (int y = 0; y < n; ++y)
                if (from[y] < 0 && room[x][y] > 0) from[y] = x, q.push(y);
        }
        if (from[t] < 0) return total;                        // no path left: the flow is maximum
        ll push = LLONG_MAX;
        for (int y = t; y != s; y = from[y]) push = min(push, room[from[y]][y]);
        for (int y = t; y != s; y = from[y]) room[from[y]][y] -= push, room[y][from[y]] += push;
        total += push;
    }
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> edges(m);
    for (auto& [u, v, c] : edges) cin >> u >> v >> c, --u, --v;
    cout << edmondsKarp(n, edges, 0, n - 1) << "\n";
}
