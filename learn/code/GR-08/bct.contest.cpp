#include <bits/stdc++.h>
using namespace std;
// [region snippet]
struct Graph {
    int n, m = 0;
    vector<vector<pair<int, int>>> adj;            // (neighbour, edge id)
    vector<pair<int, int>> edges;
    Graph(int size) : n(size), adj(size + 1) {}
    void add(int a, int b) {
        adj[a].push_back({b, m});
        adj[b].push_back({a, m});
        edges.push_back({a, b});
        ++m;
    }
};
// block-cut tree: vertices 1..n plus one node per block
struct BlockCut {
    int total;
    vector<int> tin, low, st, par, depth;
    vector<vector<int>> tree;
    int timer = 0;
    BlockCut(const Graph& g) : total(g.n), tin(g.n + 1), low(g.n + 1), tree(g.n + 1) {
        function<void(int)> dfs = [&](int v) {
            tin[v] = low[v] = ++timer;
            st.push_back(v);
            for (auto [to, id] : g.adj[v]) {
                if (tin[to]) {
                    low[v] = min(low[v], tin[to]);
                    continue;
                }
                dfs(to);
                low[v] = min(low[v], low[to]);
                if (low[to] >= tin[v]) {            // v and the stack above `to` form a block
                    tree.push_back({});
                    int b = ++total, x;
                    do {
                        x = st.back();
                        st.pop_back();
                        link(b, x);
                    } while (x != to);
                    link(b, v);
                }
            }
        };
        dfs(1);                                     // the graph is connected
    }
    void link(int a, int b) {
        tree[a].push_back(b);
        tree[b].push_back(a);
    }
};
// cut vertices strictly between a and b: the vertex nodes inside the tree path
int between(const BlockCut& t, int n, int a, int b) {
    if (a == b) return 0;
    vector<int> par(t.total + 1, 0), q = {a};
    par[a] = a;
    for (size_t i = 0; i < q.size(); ++i)
        for (int u : t.tree[q[i]])
            if (!par[u]) par[u] = q[i], q.push_back(u);
    int count = 0;
    for (int x = par[b]; x != a; x = par[x]) count += x <= n;
    return count;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    int q;
    cin >> q;
    BlockCut t(g);
    // root the block-cut tree once, then walk both query nodes up to where they meet
    int total = t.total, root = 1;
    vector<int> par(total + 1, 0), depth(total + 1, 0), order = {root};
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        for (int u : t.tree[v])
            if (u != par[v]) {
                par[u] = v;
                depth[u] = depth[v] + 1;
                order.push_back(u);
            }
    }
    auto lca = [&](int a, int b) {
        while (a != b) {
            if (depth[a] < depth[b]) swap(a, b);
            a = par[a];
        }
        return a;
    };
    while (q--) {
        int a, b;
        cin >> a >> b;
        if (a == b) { cout << 0 << "\n"; continue; }
        int c = lca(a, b);
        int count = 0;
        for (int x = a; x != c; x = par[x]) count += x != a && x <= n;
        for (int x = b; x != c; x = par[x]) count += x != b && x <= n;
        count += c <= n && c != a && c != b;
        cout << count << "\n";
    }
}
