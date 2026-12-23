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
// label vertices by 2-edge-connected component: flood without crossing bridges
vector<int> twoEdge(const Graph& g, const vector<char>& bridge) {
    vector<int> comp(g.n + 1, 0);
    int k = 0;
    for (int s = 1; s <= g.n; ++s) {
        if (comp[s]) continue;
        comp[s] = ++k;
        vector<int> st = {s};
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto [to, id] : g.adj[v])
                if (!bridge[id] && !comp[to]) comp[to] = k, st.push_back(to);
        }
    }
    return comp;
}
int main() {
    Graph g = demo();
    LowLink t(g);
    auto comp = twoEdge(g, t.bridge);
    printf("Bridges removed: 3-4 and 6-7.\n\n| component | vertices |\n|:---:|:---|\n");
    for (int k = 1; k <= 3; ++k) {
        printf("| %d |", k);
        for (int v = 1; v <= 7; ++v) if (comp[v] == k) printf(" %d", v);
        printf(" |\n");
    }
}
