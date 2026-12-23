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
// orient every edge along the depth-first walk: tree edges down, back edges up
vector<pair<int, int>> orient(const Graph& g) {
    vector<int> tin(g.n + 1, 0);
    vector<char> used(g.m, 0);
    vector<pair<int, int>> out(g.m);
    int timer = 0;
    function<void(int)> dfs = [&](int v) {
        tin[v] = ++timer;
        for (auto [to, id] : g.adj[v]) {
            if (used[id]) continue;
            used[id] = 1;
            out[id] = {v, to};
            if (!tin[to]) dfs(to);
        }
    };
    for (int v = 1; v <= g.n; ++v)
        if (!tin[v]) dfs(v);
    return out;
}
bool strong(int n, const vector<pair<int, int>>& arcs) {
    for (int dir = 0; dir < 2; ++dir) {
        vector<vector<int>> to(n + 1);
        for (auto [a, b] : arcs)
            if (dir) to[b].push_back(a);
            else to[a].push_back(b);
        vector<char> seen(n + 1, 0);
        vector<int> st = {1};
        seen[1] = 1;
        int reached = 1;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (int u : to[v])
                if (!seen[u]) seen[u] = 1, ++reached, st.push_back(u);
        }
        if (reached != n) return false;
    }
    return true;
}
int main() {
    Graph g(5);
    for (auto [a, b] : vector<pair<int, int>>{{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}, {5, 2}}) g.add(a, b);
    auto arcs = orient(g);
    printf("Edges: 1-2, 2-3, 3-1, 3-4, 4-5, 5-2.\n\n| edge | direction chosen |\n|:---:|:---:|\n");
    for (int e = 0; e < g.m; ++e) printf("| %s | %d to %d |\n", name(g, e).c_str(), arcs[e].first, arcs[e].second);
    printf("\nStrongly connected: %s.\n", strong(5, arcs) ? "yes" : "no");
}
