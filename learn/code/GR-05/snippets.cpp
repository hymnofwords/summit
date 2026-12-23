// Snippets for GR-05 (minimum spanning trees). Every region is shown in an article; main() checks them with asserts.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <numeric>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

struct Edge { int a, b; long long w; };

struct DSU {
    vector<int> parent, size;
    explicit DSU(int n) : parent(n + 1), size(n + 1, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

// [region kruskal]
// Kruskal: sort by cost, keep an edge when its ends are in different groups. Returns the total; picked gets the kept edges.
long long kruskal(int n, vector<Edge> edges, vector<Edge>& picked) {
    sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) { return x.w < y.w; });
    DSU dsu(n);
    long long total = 0;
    for (const Edge& e : edges) {
        if (picked.size() + 1 == (size_t)n) break;          // a tree has n - 1 edges: stop as soon as we have them
        if (dsu.unite(e.a, e.b)) {
            picked.push_back(e);
            total += e.w;
        }
    }
    return total;
}
// [endregion]

// [region prim-heap]
// Prim with a lazy heap: grow one tree from town 1, always taking the cheapest link that leaves it.
// Returns the total cost, or -1 if some town cannot be reached.
long long prim(int n, const vector<vector<pair<int, long long>>>& adj) {
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;   // (cost of the link, town it reaches)
    vector<bool> inside(n + 1, false);
    long long total = 0;
    int joined = 0;
    heap.push({0, 1});
    while (!heap.empty()) {
        auto [cost, v] = heap.top();
        heap.pop();
        if (inside[v]) continue;                            // stale entry: the town joined through a cheaper link already
        inside[v] = true;
        total += cost;
        ++joined;
        for (auto [u, w] : adj[v])
            if (!inside[u]) heap.push({w, u});
    }
    return joined == n ? total : -1;
}
// [endregion]

// [region boruvka-round]
// One round of Boruvka: every group picks its cheapest outgoing edge (ties: the earlier edge). Returns how many merges happened.
int boruvkaRound(int n, const vector<Edge>& edges, DSU& dsu, long long& total) {
    vector<int> cheapest(n + 1, -1);
    for (int i = 0; i < (int)edges.size(); ++i) {
        int ga = dsu.find(edges[i].a), gb = dsu.find(edges[i].b);
        if (ga == gb) continue;
        for (int g : {ga, gb})
            if (cheapest[g] < 0 || edges[i].w < edges[cheapest[g]].w) cheapest[g] = i;
    }
    int merges = 0;
    for (int g = 1; g <= n; ++g)
        if (cheapest[g] >= 0 && dsu.unite(edges[cheapest[g]].a, edges[cheapest[g]].b)) {
            total += edges[cheapest[g]].w;
            ++merges;
        }
    return merges;
}
// [endregion]

// [region cut-lightest]
// The cut rule in code: among the edges that cross the cut (one end inside, one outside), the cheapest is safe.
// Returns its index, or -1 if no edge crosses.
int lightestAcrossCut(const vector<Edge>& edges, const vector<bool>& inside) {
    int best = -1;
    for (int i = 0; i < (int)edges.size(); ++i) {
        if (inside[edges[i].a] == inside[edges[i].b]) continue;
        if (best < 0 || edges[i].w < edges[best].w) best = i;
    }
    return best;
}
// [endregion]

// [region classes]
// Weight classes: for edges sorted by cost, count in each class how many edges could join two groups and how many do.
// Returns one pair {candidates, taken} per distinct cost.
vector<pair<int, int>> classCounts(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) { return x.w < y.w; });
    DSU dsu(n);
    vector<pair<int, int>> result;
    size_t i = 0;
    while (i < edges.size()) {
        size_t j = i;
        while (j < edges.size() && edges[j].w == edges[i].w) ++j;
        int candidates = 0, taken = 0;
        for (size_t k = i; k < j; ++k) candidates += dsu.find(edges[k].a) != dsu.find(edges[k].b);   // look before changing anything
        for (size_t k = i; k < j; ++k) taken += dsu.unite(edges[k].a, edges[k].b);
        result.push_back({candidates, taken});
        i = j;
    }
    return result;
}
// [endregion]

// [region max-forest]
// Largest total of a cycle-free set of edges: heaviest first, and never take an edge that is not positive.
long long maxForest(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) { return x.w > y.w; });
    DSU dsu(n);
    long long total = 0;
    for (const Edge& e : edges) {
        if (e.w <= 0) break;
        if (dsu.unite(e.a, e.b)) total += e.w;
    }
    return total;
}
// [endregion]

// [region bottleneck]
// Smallest possible dearest edge on a route from s to t: add edges cheapest first until s and t meet. -1 if they never do.
long long bottleneck(int n, vector<Edge> edges, int s, int t) {
    if (s == t) return 0;
    sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) { return x.w < y.w; });
    DSU dsu(n);
    for (const Edge& e : edges) {
        dsu.unite(e.a, e.b);
        if (dsu.find(s) == dsu.find(t)) return e.w;         // the edge that closed the gap is the dearest one needed
    }
    return -1;
}
// [endregion]

// [region swap]
// Best single swap: add a non-tree edge, drop the dearest edge on the tree path between its ends.
// pathMax[u][v] holds that dearest edge. Returns the cheapest total of a different tree, or -1.
long long bestSwap(long long treeTotal, const vector<Edge>& nonTree, const vector<vector<long long>>& pathMax) {
    long long best = -1;
    for (const Edge& e : nonTree) {
        if (e.a == e.b) continue;                           // a loop can never be in a tree
        long long candidate = treeTotal + e.w - pathMax[e.a][e.b];
        if (best < 0 || candidate < best) best = candidate;
    }
    return best;
}
// [endregion]

// [region cluster]
// k groups with the largest spacing: run Kruskal until k groups remain; the next edge that would merge two of them is the spacing.
long long maxSpacing(int n, int k, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) { return x.w < y.w; });
    DSU dsu(n);
    int groups = n;
    for (const Edge& e : edges) {
        if (dsu.find(e.a) == dsu.find(e.b)) continue;
        if (groups == k) return e.w;
        dsu.unite(e.a, e.b);
        --groups;
    }
    return -1;
}
// [endregion]

// [region krt-build]
// Kruskal reconstruction tree: towns are leaves 1..n; every merge makes a new node (n+1, n+2, ...) above the two groups it joins.
struct ReconstructionTree {
    int n, nodes;
    vector<long long> value;                                // 0 on leaves, the cost of the merging edge on inner nodes
    vector<int> up, leaves;                                 // parent of each node (0 = root) and the towns below it
    ReconstructionTree(int towns, vector<Edge> edges) : n(towns), nodes(towns), value(2 * towns + 1, 0), up(2 * towns + 1, 0), leaves(2 * towns + 1, 0) {
        sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) { return x.w < y.w; });
        vector<int> top(2 * n + 1);                         // top[x] = the highest node built over the group of town x so far
        iota(top.begin(), top.end(), 0);
        DSU dsu(n);
        for (int v = 1; v <= n; ++v) leaves[v] = 1;
        for (const Edge& e : edges) {
            int ga = dsu.find(e.a), gb = dsu.find(e.b);
            if (ga == gb) continue;
            int x = ++nodes;
            value[x] = e.w;
            leaves[x] = leaves[top[ga]] + leaves[top[gb]];
            up[top[ga]] = up[top[gb]] = x;
            dsu.unite(e.a, e.b);
            top[dsu.find(e.a)] = x;
        }
    }
};
// [endregion]

// [region krt-climb]
// How many towns can be reached from v with edges of cost at most limit? Climb while the parent was made by an edge we may use.
int reachable(const ReconstructionTree& t, int v, long long limit) {
    while (t.up[v] != 0 && t.value[t.up[v]] <= limit) v = t.up[v];
    return t.leaves[v];
}
// [endregion]

int main() {
    // 5 towns: edges (1,2,1) (2,3,2) (3,4,3) (4,5,4) (1,5,10) (2,4,3)
    vector<Edge> g = {{1, 2, 1}, {2, 3, 2}, {3, 4, 3}, {4, 5, 4}, {1, 5, 10}, {2, 4, 3}};
    vector<Edge> picked;
    assert(kruskal(5, g, picked) == 10 && picked.size() == 4);
    vector<vector<pair<int, long long>>> adj(6);
    for (const Edge& e : g) adj[e.a].push_back({e.b, e.w}), adj[e.b].push_back({e.a, e.w});
    assert(prim(5, adj) == 10);
    vector<vector<pair<int, long long>>> split(4);          // towns 1-2 and 3 apart from town 4: not connected
    split[1].push_back({2, 1}), split[2].push_back({1, 1});
    assert(prim(3, split) == -1);
    DSU d(5);
    long long tot = 0;
    int rounds = 0;
    while (boruvkaRound(5, g, d, tot) > 0) ++rounds;
    assert(tot == 10 && rounds == 1);                       // every group has an exit, and one round already joins all five towns
    vector<bool> side = {false, true, true, false, false, false};   // inside = {1, 2}
    assert(g[lightestAcrossCut(g, side)].w == 2);
    auto cc = classCounts(5, g);
    assert(cc.size() == 5 && cc[2] == make_pair(2, 1));     // cost 3: (3,4) and (2,4) are both candidates, only one is taken
    assert(maxForest(4, {{1, 2, 5}, {2, 3, -1}, {1, 3, 4}, {3, 4, 0}}) == 9);
    assert(bottleneck(5, g, 1, 5) == 4 && bottleneck(5, g, 3, 3) == 0);
    assert(bottleneck(3, {{1, 2, 1}}, 1, 3) == -1);
    // runner-up on a triangle 1-2 (1), 2-3 (2), 1-3 (5): tree {1-2, 2-3} = 3, swap gives 1 + 5 = 6
    vector<vector<long long>> pm(4, vector<long long>(4, 0));
    pm[1][3] = pm[3][1] = 2;
    assert(bestSwap(3, {{1, 3, 5}}, pm) == 6);
    assert(maxSpacing(5, 2, g) == 4 && maxSpacing(5, 3, g) == 3);
    assert(maxSpacing(5, 5, g) == 1 && maxSpacing(5, 1, g) == -1);
    ReconstructionTree t(5, g);
    assert(t.nodes == 9);
    assert(reachable(t, 1, 0) == 1 && reachable(t, 1, 1) == 2 && reachable(t, 4, 3) == 4 && reachable(t, 5, 3) == 1 && reachable(t, 5, 4) == 5);
    puts("snippets ok");
}
