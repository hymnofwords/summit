#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
using Graph = vector<vector<pair<int, ll>>>;
const ll FAR = LLONG_MAX / 4;
vector<ll> dijkstra(const Graph& g, int s) {
    vector<ll> d(g.size(), FAR);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [x, v] = pq.top();
        pq.pop();
        if (x != d[v]) continue;
        for (auto [to, w] : g[v])
            if (x + w < d[to]) d[to] = x + w, pq.push({x + w, to});
    }
    return d;
}
// vertices and edges (by index) that lie on every shortest path from vertex 0 to vertex n-1
pair<vector<int>, vector<int>> essential(int n, const vector<array<ll, 3>>& e) {
    Graph g(n), back(n);
    for (auto [u, v, w] : e) g[u].push_back({(int)v, w}), back[v].push_back({(int)u, w});
    vector<ll> from = dijkstra(g, 0), to = dijkstra(back, n - 1);
    ll total = from[n - 1];
    if (total == FAR) return {};
    vector<ll> at;                                              // distances of vertices on some shortest path
    for (int v = 0; v < n; ++v)
        if (from[v] + to[v] == total) at.push_back(from[v]);
    sort(at.begin(), at.end());
    vector<int> same;                                           // vertices sharing each distance
    vector<ll> point;
    for (ll x : at) {
        if (point.empty() || point.back() != x) point.push_back(x), same.push_back(0);
        ++same.back();
    }
    int p = point.size();
    auto index = [&](ll x) { return int(lower_bound(point.begin(), point.end(), x) - point.begin()); };
    auto used = [&](int i) { return from[e[i][0]] + e[i][2] + to[e[i][1]] == total; };
    vector<int> cover(p + 1, 0), jump(p + 1, 0);
    for (int i = 0; i < (int)e.size(); ++i)
        if (used(i)) {
            int a = index(from[e[i][0]]), b = index(from[e[i][1]]);
            ++cover[a], --cover[b];                             // gaps a..b-1
            ++jump[a + 1], --jump[b];                           // points strictly inside
        }
    vector<int> crowded(p + 1, 0);                              // prefix count of gaps with two or more edges
    for (int j = 0, c = 0; j < p; ++j) {
        c += cover[j];
        crowded[j + 1] = crowded[j] + (c > 1);
    }
    for (int j = 1; j <= p; ++j) jump[j] += jump[j - 1];
    pair<vector<int>, vector<int>> answer;
    for (int v = 0; v < n; ++v)
        if (from[v] + to[v] == total) {
            int j = index(from[v]);
            if (same[j] == 1 && jump[j] == 0) answer.first.push_back(v);
        }
    for (int i = 0; i < (int)e.size(); ++i)
        if (used(i) && crowded[index(from[e[i][1]])] == crowded[index(from[e[i][0]])]) answer.second.push_back(i);
    return answer;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 3>> e(m);
    for (auto& [u, v, w] : e) cin >> u >> v >> w;
    auto [vs, es] = essential(n, e);
    cout << "v";
    for (int v : vs) cout << " " << v;
    cout << "\ne";
    for (int i : es) cout << " " << i;
    cout << "\n";
}
