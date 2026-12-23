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
int main() {
    int n, q;
    cin >> n;
    Tree t(n);
    for (int i = 1; i < n; ++i) { int a, b; cin >> a >> b; t.add(a, b); }
    t.build();
    cin >> q;
    // [region snippet]
    while (q--) {
        int a, b; cin >> a >> b;
        if (t.depth[a] < t.depth[b]) swap(a, b);
        for (int j = LOG - 1; j >= 0; --j)
            if (t.depth[a] - (1 << j) >= t.depth[b]) a = t.up[a][j];
        for (int j = LOG - 1; j >= 0; --j)
            if (t.up[a][j] != t.up[b][j]) a = t.up[a][j], b = t.up[b][j];
        cout << (a == b ? a : t.up[a][0]) << "\n";
    }
    // [endregion]
}
