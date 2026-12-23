// Brute force: Dijkstra with a priority queue.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& s : g) cin >> s;
    string name = "UDLR";
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    vector<int> dist(h * w, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [dv, v] = pq.top(); pq.pop();
        if (dv > dist[v]) continue;
        for (int d = 0; d < 4; ++d) {
            int nr = v / w + dr[d], nc = v % w + dc[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            int cost = g[v / w][v % w] == name[d] ? 0 : 1, u = nr * w + nc;
            if (dv + cost < dist[u]) { dist[u] = dv + cost; pq.push({dist[u], u}); }
        }
    }
    cout << dist[h * w - 1] << "\n";
}
