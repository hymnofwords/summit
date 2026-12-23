#include <bits/stdc++.h>
using namespace std;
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
struct LowLink {
    const Graph& g;
    vector<int> tin, low;
    vector<char> bridge, cut;
    int timer = 0;
    LowLink(const Graph& graph) : g(graph), tin(g.n + 1), low(g.n + 1), bridge(g.m), cut(g.n + 1) {
        for (int v = 1; v <= g.n; ++v)
            if (!tin[v]) dfs(v, -1);
    }
    void dfs(int v, int parentEdge) {
        tin[v] = low[v] = ++timer;
        int children = 0;
        for (auto [to, id] : g.adj[v]) {
            if (id == parentEdge) continue;         // skip the edge we came by, not the vertex
            if (tin[to]) {
                low[v] = min(low[v], tin[to]);      // back edge
            } else {
                dfs(to, id);
                ++children;
                low[v] = min(low[v], low[to]);
                if (low[to] > tin[v]) bridge[id] = 1;
                if (parentEdge != -1 && low[to] >= tin[v]) cut[v] = 1;
            }
        }
        if (parentEdge == -1 && children >= 2) cut[v] = 1;
    }
};
Graph demo() {
    Graph g(7);
    for (auto [a, b] : vector<pair<int, int>>{{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}, {5, 6}, {6, 4}, {6, 7}}) g.add(a, b);
    return g;
}
string name(const Graph& g, int e) { return to_string(g.edges[e].first) + "-" + to_string(g.edges[e].second); }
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
int main() {
    Graph g = demo();
    BlockCut t(g);
    printf("Vertex nodes are 1..7, block nodes are B8 onwards.\n\n| block node | vertices joined to it |\n|:---:|:---|\n");
    for (int b = 8; b <= t.total; ++b) {
        vector<int> v = t.tree[b];
        sort(v.begin(), v.end());
        printf("| B%d |", b);
        for (int x : v) printf(" %d", x);
        printf(" |\n");
    }
    printf("\nCut vertices strictly between 1 and 7: %d (vertices 3, 4 and 6).\n", between(t, 7, 1, 7));
}
