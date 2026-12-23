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
int main() {
    Graph g = demo();
    LowLink t(g);
    printf("Edges: 1-2, 2-3, 3-1, 3-4, 4-5, 5-6, 6-4, 6-7. The walk starts at 1.\n\n| edge | kind | why |\n|:---:|:---:|:---|\n");
    for (int e = 0; e < g.m; ++e) {
        auto [a, b] = g.edges[e];
        bool treeEdge = abs(t.tin[a] - t.tin[b]) == 1;
        printf("| %s | %s | %s |\n", name(g, e).c_str(), treeEdge ? "tree" : "back", treeEdge ? "it first reaches a new vertex" : "it returns to an ancestor");
    }
    printf("\nSix tree edges for seven vertices, and two back edges.\n");
}
