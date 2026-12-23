// Reusable pieces for GR-04, each with a tiny assert-tested main at the bottom.
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdio>
#include <queue>
#include <vector>
using namespace std;
using ll = long long;

struct Edge { int to; ll cost; };
using Graph = vector<vector<Edge>>;
const ll INF = LLONG_MAX / 4;                       // large, yet INF + INF still fits in 64 bits

// [region dijkstra]
// Cheapest distance from `source` to every node. Needs every cost >= 0. Unreachable nodes keep INF.
vector<ll> dijkstra(const Graph& g, int source, vector<int>* parent = nullptr) {
    vector<ll> dist(g.size(), INF);
    if (parent) parent->assign(g.size(), -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> heap;     // smallest distance on top
    dist[source] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [d, v] = heap.top();
        heap.pop();
        if (d > dist[v]) continue;                                           // stale copy: v was improved after this was pushed
        for (Edge e : g[v])
            if (d + e.cost < dist[e.to]) {
                dist[e.to] = d + e.cost;
                if (parent) (*parent)[e.to] = v;
                heap.push({dist[e.to], e.to});
            }
    }
    return dist;
}
// [endregion]

// [region path-rebuild]
// The route from the source to `target`, read off the parent array by walking backwards. Empty if unreachable.
vector<int> routeTo(const vector<int>& parent, const vector<ll>& dist, int target) {
    vector<int> route;
    if (dist[target] >= INF) return route;
    for (int v = target; v != -1; v = parent[v]) route.push_back(v);
    reverse(route.begin(), route.end());
    return route;
}
// [endregion]

// [region count-paths]
// How many cheapest routes reach each node, modulo 1e9+7. Needs every cost > 0 so that equal totals are settled in order.
vector<ll> dijkstraCounting(const Graph& g, int source, vector<ll>& ways) {
    const ll MOD = 1000000007;
    vector<ll> dist(g.size(), INF);
    ways.assign(g.size(), 0);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> heap;
    dist[source] = 0;
    ways[source] = 1;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [d, v] = heap.top();
        heap.pop();
        if (d > dist[v]) continue;
        for (Edge e : g[v]) {
            if (d + e.cost < dist[e.to]) {                 // strictly better: forget the old count
                dist[e.to] = d + e.cost;
                ways[e.to] = ways[v];
                heap.push({dist[e.to], e.to});
            } else if (d + e.cost == dist[e.to]) {         // a tie: add the routes that arrive this way
                ways[e.to] = (ways[e.to] + ways[v]) % MOD;
            }
        }
    }
    return dist;
}
// [endregion]

// [region bellman-ford]
struct Arrow { int from, to; ll cost; };

// Cheapest distances from `source` when costs may be negative. Returns false if a negative cycle can be reached from the source.
bool bellmanFord(int n, const vector<Arrow>& arrows, int source, vector<ll>& dist) {
    dist.assign(n + 1, INF);
    dist[source] = 0;
    for (int round = 1; round <= n; ++round) {                       // a cheapest route has at most n - 1 arrows
        bool changed = false;
        for (Arrow a : arrows)
            if (dist[a.from] < INF && dist[a.from] + a.cost < dist[a.to]) {
                dist[a.to] = dist[a.from] + a.cost;
                changed = true;
            }
        if (!changed) return true;                                   // settled early
        if (round == n) return false;                                // still improving after n rounds: a negative cycle
    }
    return true;
}
// [endregion]

// [region spfa]
// Bellman-Ford that only revisits nodes whose distance just dropped. Same input rules; returns false on a negative cycle.
bool spfa(const Graph& g, int source, vector<ll>& dist) {
    int n = g.size() - 1;
    dist.assign(n + 1, INF);
    vector<int> uses(n + 1, 0);                      // how many times each node entered the queue
    vector<char> waiting(n + 1, 0);
    queue<int> q;
    dist[source] = 0;
    q.push(source);
    waiting[source] = 1;
    uses[source] = 1;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        waiting[v] = 0;
        for (Edge e : g[v])
            if (dist[v] + e.cost < dist[e.to]) {
                dist[e.to] = dist[v] + e.cost;
                if (!waiting[e.to]) {
                    if (++uses[e.to] > n) return false;      // a node queued more than n times: negative cycle
                    waiting[e.to] = 1;
                    q.push(e.to);
                }
            }
    }
    return true;
}
// [endregion]

// [region floyd-warshall]
// All-pairs cheapest distances in place. d[i][i] starts at 0, missing edges at INF. Costs may be negative.
// Afterwards d[i][i] < 0 for exactly the nodes that lie on a negative cycle.
void floydWarshall(vector<vector<ll>>& d) {
    int n = d.size();
    for (int k = 0; k < n; ++k)                       // round k: allow node k as a stop in the middle
        for (int i = 0; i < n; ++i) {
            if (d[i][k] >= INF) continue;             // do not build on "unreachable"
            for (int j = 0; j < n; ++j)
                if (d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        }
}
// [endregion]

// [region dag-order]
// Cheapest distances in a DAG: process the nodes in topological order (Kahn's method) and relax once. Costs may be negative.
vector<ll> dagShortest(const Graph& g, int source) {
    int n = g.size() - 1;
    vector<int> indeg(n + 1, 0), order;
    for (int v = 1; v <= n; ++v)
        for (Edge e : g[v]) ++indeg[e.to];
    queue<int> q;
    for (int v = 1; v <= n; ++v)
        if (indeg[v] == 0) q.push(v);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        order.push_back(v);
        for (Edge e : g[v])
            if (--indeg[e.to] == 0) q.push(e.to);
    }
    vector<ll> dist(n + 1, INF);
    dist[source] = 0;
    for (int v : order)
        if (dist[v] < INF)
            for (Edge e : g[v]) dist[e.to] = min(dist[e.to], dist[v] + e.cost);
    return dist;
}
// [endregion]

int main() {
    // Graph: 1-2 (2), 1-3 (5), 2-3 (1), 2-4 (7), 3-4 (2), undirected; node 5 is alone.
    Graph g(6);
    auto add = [&](int a, int b, ll c) { g[a].push_back({b, c}); g[b].push_back({a, c}); };
    add(1, 2, 2); add(1, 3, 5); add(2, 3, 1); add(2, 4, 7); add(3, 4, 2);
    vector<int> parent;
    vector<ll> d = dijkstra(g, 1, &parent);
    assert(d[1] == 0 && d[2] == 2 && d[3] == 3 && d[4] == 5 && d[5] == INF);
    assert((routeTo(parent, d, 4) == vector<int>{1, 2, 3, 4}));
    assert(routeTo(parent, d, 5).empty());

    vector<ll> ways;
    dijkstraCounting(g, 1, ways);
    assert(ways[4] == 1 && ways[3] == 1);
    Graph h(5);                                       // two equal routes 1-2-4 and 1-3-4, costs 2 + 2 and 1 + 3
    auto addH = [&](int a, int b, ll c) { h[a].push_back({b, c}); h[b].push_back({a, c}); };
    addH(1, 2, 2); addH(2, 4, 2); addH(1, 3, 1); addH(3, 4, 3);
    dijkstraCounting(h, 1, ways);
    assert(ways[4] == 2);

    vector<Arrow> arrows = {{1, 2, 4}, {2, 3, -3}, {1, 3, 2}, {3, 4, 1}};
    vector<ll> bf;
    assert(bellmanFord(4, arrows, 1, bf) && bf[3] == 1 && bf[4] == 2);
    arrows.push_back({3, 2, 1});                      // 2 -> 3 -> 2 costs -2: a negative cycle
    assert(!bellmanFord(4, arrows, 1, bf));

    Graph s(5);
    s[1].push_back({2, 4}); s[2].push_back({3, -3}); s[1].push_back({3, 2}); s[3].push_back({4, 1});
    vector<ll> sp;
    assert(spfa(s, 1, sp) && sp[3] == 1 && sp[4] == 2);
    s[3].push_back({2, 1});
    assert(!spfa(s, 1, sp));

    vector<vector<ll>> fw(4, vector<ll>(4, INF));
    for (int i = 0; i < 4; ++i) fw[i][i] = 0;
    fw[0][1] = 3; fw[1][2] = -1; fw[2][3] = 2; fw[0][3] = 9;
    floydWarshall(fw);
    assert(fw[0][3] == 4 && fw[3][0] >= INF);
    fw[3][1] = -2;                                     // 1 -> 2 -> 3 -> 1 costs -1
    floydWarshall(fw);
    assert(fw[1][1] < 0 && fw[0][0] == 0);

    Graph dag(5);
    dag[1].push_back({2, 3}); dag[1].push_back({3, 1}); dag[3].push_back({2, 1}); dag[2].push_back({4, -2});
    vector<ll> dd = dagShortest(dag, 1);
    assert(dd[2] == 2 && dd[4] == 0 && dd[3] == 1);
    puts("snippets ok");
}
