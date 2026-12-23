#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region colour]
// colour the edges of a bipartite graph with as many colours as the largest degree
vector<int> colourEdges(int left, int right, const vector<pair<int, int>>& edges) {
    int n = left + right, D = 0;
    vector<int> degree(n, 0);
    for (auto [u, v] : edges) D = max({D, ++degree[u], ++degree[left + v]});
    vector<vector<int>> at(n, vector<int>(D, -1));    // at[x][c] = edge of colour c at vertex x
    vector<int> colour(edges.size());
    auto freeAt = [&](int x) { return (int)(find(at[x].begin(), at[x].end(), -1) - at[x].begin()); };
    for (int e = 0; e < (int)edges.size(); ++e) {
        int u = edges[e].first, v = left + edges[e].second;
        int cu = freeAt(u), cv = freeAt(v);
        if (cu != cv) {
            // cu is taken at v: swap cu and cv along the path that starts at v with colour cu
            vector<int> path;
            for (int x = v, c = cu; at[x][c] != -1; c = cu ^ cv ^ c) {
                int f = at[x][c];
                path.push_back(f);
                x = edges[f].first + left + edges[f].second - x;   // the other end of f
            }
            for (int f : path) at[edges[f].first][colour[f]] = at[left + edges[f].second][colour[f]] = -1;
            for (int f : path) {
                colour[f] = cu ^ cv ^ colour[f];
                at[edges[f].first][colour[f]] = at[left + edges[f].second][colour[f]] = f;
            }
        }
        colour[e] = cu;
        at[u][cu] = at[v][cu] = e;
    }
    return colour;
}
// [endregion]
struct Flow {                                         // Dinic, as in GR-10.03
    struct Arc { int to; ll cap; };
    vector<Arc> arcs;
    vector<vector<int>> out;
    vector<int> dist, it;
    explicit Flow(int n) : out(n) {}
    void add(int a, int b, ll c) {
        out[a].push_back((int)arcs.size()), arcs.push_back({b, c});
        out[b].push_back((int)arcs.size()), arcs.push_back({a, 0});
    }
    bool levels(int s, int t) {
        dist.assign(out.size(), -1);
        queue<int> q;
        q.push(s), dist[s] = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int i : out[v]) if (arcs[i].cap > 0 && dist[arcs[i].to] < 0) dist[arcs[i].to] = dist[v] + 1, q.push(arcs[i].to);
        }
        return dist[t] >= 0;
    }
    ll push(int v, int t, ll f) {
        if (v == t) return f;
        for (int& k = it[v]; k < (int)out[v].size(); ++k) {
            int i = out[v][k];
            if (arcs[i].cap <= 0 || dist[arcs[i].to] != dist[v] + 1) continue;
            if (ll got = push(arcs[i].to, t, min(f, arcs[i].cap))) return arcs[i].cap -= got, arcs[i ^ 1].cap += got, got;
        }
        return 0;
    }
    ll run(int s, int t) {
        ll total = 0;
        while (levels(s, t)) {
            it.assign(out.size(), 0);
            while (ll f = push(s, t, LLONG_MAX)) total += f;
        }
        return total;
    }
};
// [region densest]
// the group of vertices with the largest (edges inside) / (vertices), returned as (edges, vertices)
pair<ll, ll> densest(int n, const vector<pair<int, int>>& edges) {
    int m = (int)edges.size();
    if (m == 0) return {0, 1};
    ll p = m, q = n;                                  // the whole graph is the first guess
    while (true) {
        // an edge earns q, a vertex costs p: is there a group with q * edges - p * vertices > 0?
        Flow f(m + n + 2);
        int s = m + n, t = s + 1;
        for (int e = 0; e < m; ++e) {
            f.add(s, e, q);
            f.add(e, m + edges[e].first, LLONG_MAX / 4);
            f.add(e, m + edges[e].second, LLONG_MAX / 4);
        }
        for (int v = 0; v < n; ++v) f.add(m + v, t, p);
        if (f.run(s, t) == (ll)m * q) return {p, q};  // no profit: the guess is the best density
        ll inside = 0, size = 0;                      // vertices on the source side form a better group
        for (int e = 0; e < m; ++e) inside += f.dist[e] >= 0;
        for (int v = 0; v < n; ++v) size += f.dist[m + v] >= 0;
        p = inside, q = size;
    }
}
// [endregion]
int main() {
    int l, r, m;
    cin >> l >> r >> m;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v;
    vector<int> c = colourEdges(l, r, e);
    set<pair<int, int>> used;
    bool ok = true;
    int most = 0;
    for (int i = 0; i < m; ++i) {
        ok &= used.insert({e[i].first, c[i]}).second && used.insert({l + e[i].second, c[i]}).second;
        most = max(most, c[i] + 1);
    }
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> g(k);
    for (auto& [u, v] : g) cin >> u >> v;
    auto [p, q] = densest(n, g);
    ll d = gcd(p, q);
    cout << (ok ? most : -1) << " " << p / d << "/" << q / d << "\n";
}
