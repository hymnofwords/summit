#include <bits/stdc++.h>
using namespace std;
const int LOG = 17;
struct Tree {
    int n;
    vector<vector<pair<int, int>>> g;              // neighbour, edge weight
    vector<int> order, depth;
    vector<array<int, LOG>> up;                    // up[v][j] = 2^j-th ancestor, 0 if none
    vector<long long> dist;
    Tree(int size) : n(size), g(size + 1), depth(size + 1), up(size + 1), dist(size + 1) {}
    void add(int a, int b, int w = 1) { g[a].push_back({b, w}); g[b].push_back({a, w}); }
    void build() {
        order = {1};
        up[1].fill(0);
        for (size_t i = 0; i < order.size(); ++i) {
            int v = order[i];
            for (auto [to, w] : g[v]) {
                if (to == up[v][0]) continue;
                depth[to] = depth[v] + 1;
                dist[to] = dist[v] + w;
                up[to][0] = v;
                for (int j = 1; j < LOG; ++j) up[to][j] = up[up[to][j - 1]][j - 1];   // ancestors are done already
                order.push_back(to);
            }
        }
    }
    int kth(int v, int k) const {                  // 0 if there is no such ancestor
        if (k > depth[v]) return 0;
        for (int j = 0; j < LOG; ++j)
            if (k >> j & 1) v = up[v][j];
        return v;
    }
    int lca(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);
        a = kth(a, depth[a] - depth[b]);           // same depth
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; --j)
            if (up[a][j] != up[b][j]) a = up[a][j], b = up[b][j];
        return up[a][0];
    }
};
struct MaxLift {
    const Tree& t;
    vector<array<int, LOG>> mx;                    // mx[v][j] = largest edge on the 2^j jump from v
    MaxLift(const Tree& tree) : t(tree), mx(tree.n + 1) {
        for (int v : t.order) {
            mx[v].fill(0);
            for (auto [to, w] : t.g[v])
                if (to == t.up[v][0]) mx[v][0] = w;          // the edge to the parent
            for (int j = 1; j < LOG; ++j) mx[v][j] = max(mx[v][j - 1], mx[t.up[v][j - 1]][j - 1]);
        }
    }
    int query(int a, int b) const {
        int best = 0, c = t.lca(a, b);
        for (int v : {a, b}) {
            int k = t.depth[v] - t.depth[c];
            for (int j = 0; j < LOG; ++j)
                if (k >> j & 1) best = max(best, mx[v][j]), v = t.up[v][j];
        }
        return best;
    }
};
int main() {
    int n, q;
    cin >> n;
    Tree t(n);
    for (int i = 1; i < n; ++i) { int a, b, w; cin >> a >> b >> w; t.add(a, b, w); }
    t.build();
    MaxLift m(t);
    cin >> q;
    // [region snippet]
    while (q--) {
        int a, b, best = 0; cin >> a >> b;
        if (t.depth[a] < t.depth[b]) swap(a, b);
        for (int j = LOG - 1; j >= 0; --j)
            if (t.depth[a] - (1 << j) >= t.depth[b]) best = max(best, m.mx[a][j]), a = t.up[a][j];
        if (a != b) {
            for (int j = LOG - 1; j >= 0; --j)
                if (t.up[a][j] != t.up[b][j]) {
                    best = max({best, m.mx[a][j], m.mx[b][j]});
                    a = t.up[a][j], b = t.up[b][j];
                }
            best = max({best, m.mx[a][0], m.mx[b][0]});
        }
        cout << best << "\n";
    }
    // [endregion]
}
