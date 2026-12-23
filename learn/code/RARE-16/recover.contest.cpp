#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Edge { int from, to; ll cost; };
// indices of the chosen edges, one into every non-root vertex; ok = false if impossible
vector<int> chosenEdges(int n, int root, const vector<Edge>& edges, bool& ok) {
    vector<int> best(n, -1);
    for (int i = 0; i < (int)edges.size(); ++i) {
        const Edge& e = edges[i];
        if (e.from == e.to || e.to == root) continue;
        if (best[e.to] < 0 || e.cost < edges[best[e.to]].cost) best[e.to] = i;
    }
    for (int v = 0; v < n; ++v)
        if (v != root && best[v] < 0) return ok = false, vector<int>{};
    vector<int> id(n, -1), seen(n, -1);
    int parts = 0;
    for (int v = 0; v < n; ++v) {
        int u = v;
        while (u != root && seen[u] != v && id[u] < 0) seen[u] = v, u = edges[best[u]].from;
        if (u != root && seen[u] == v && id[u] < 0) {
            for (int w = edges[best[u]].from; w != u; w = edges[best[w]].from) id[w] = parts;
            id[u] = parts++;
        }
    }
    ok = true;
    if (parts == 0) {
        vector<int> result;
        for (int v = 0; v < n; ++v)
            if (v != root) result.push_back(best[v]);
        return result;
    }
    int cycles = parts;
    for (int v = 0; v < n; ++v)
        if (id[v] < 0) id[v] = parts++;
    vector<Edge> next;
    vector<int> origin;                                   // next[i] came from edges[origin[i]]
    for (int i = 0; i < (int)edges.size(); ++i) {
        const Edge& e = edges[i];
        if (id[e.from] == id[e.to]) continue;
        ll paid = id[e.to] < cycles ? edges[best[e.to]].cost : 0;
        next.push_back({id[e.from], id[e.to], e.cost - paid});
        origin.push_back(i);
    }
    vector<int> inner = chosenEdges(parts, id[root], next, ok), result;
    if (!ok) return result;
    vector<char> entered(n, 0);
    for (int i : inner) {
        result.push_back(origin[i]);
        entered[edges[origin[i]].to] = 1;                 // this vertex breaks its cycle
    }
    for (int v = 0; v < n; ++v)
        if (v != root && id[v] < cycles && !entered[v]) result.push_back(best[v]);
    return result;
}
// [endregion]
// true if parent[] is a tree from root whose cheapest matching edges add up to total
bool valid(int n, int root, const vector<Edge>& edges, const vector<int>& parent, ll total) {
    ll sum = 0;
    for (int v = 0; v < n; ++v) {
        int u = v;
        for (int step = 0; step < n && u != root; ++step) u = parent[u];
        if (u != root) return false;
        if (v == root) continue;
        ll cheapest = LLONG_MAX;
        for (auto& e : edges)
            if (e.from == parent[v] && e.to == v) cheapest = min(cheapest, e.cost);
        if (cheapest == LLONG_MAX) return false;
        sum += cheapest;
    }
    return sum == total;
}
int main() {
    int n, m, root;
    cin >> n >> m >> root;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.from >> e.to >> e.cost;
    bool ok = false;
    vector<int> ids = chosenEdges(n, root, edges, ok);
    if (!ok) { cout << -1 << "\n"; return 0; }
    ll total = 0;
    vector<int> parent(n, -1);
    for (int i : ids) total += edges[i].cost, parent[edges[i].to] = edges[i].from;
    cout << total << " " << ((int)ids.size() == n - 1 && valid(n, root, edges, parent, total) ? "OK" : "BAD") << "\n";
}
