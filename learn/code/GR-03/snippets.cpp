// Snippets for GR-03. Each region is shown in an article section; main checks every one on small graphs against a plain program.
#include <bits/stdc++.h>
using namespace std;

// [region multi-source-bfs]
// Breadth-first search from several sources at once. Every source starts in the queue at distance 0.
// dist[v] is the distance to the nearest source (-1 if none), and owner[v] is which source reaches v first.
struct Nearest {
    vector<int> dist, owner;
};
Nearest searchFromMany(const vector<vector<int>>& adj, const vector<int>& sources) {
    Nearest r{vector<int>(adj.size(), -1), vector<int>(adj.size(), -1)};
    vector<int> queue;
    for (int s : sources)
        if (r.dist[s] == -1) { r.dist[s] = 0; r.owner[s] = s; queue.push_back(s); }
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        for (int w : adj[v])
            if (r.dist[w] == -1) {
                r.dist[w] = r.dist[v] + 1;
                r.owner[w] = r.owner[v];                 // the label travels with the wave
                queue.push_back(w);
            }
    }
    return r;
}
// [endregion]

// [region super-source]
// The same thing with an ordinary search: add node 0, join it to every source, and start from 0.
// All distances come out one larger than the true ones, because of the extra step from node 0.
vector<int> searchWithSuperSource(vector<vector<int>> adj, const vector<int>& sources) {
    for (int s : sources) adj[0].push_back(s);           // node 0 must be free: nodes are numbered from 1
    vector<int> dist(adj.size(), -1), queue = {0};
    dist[0] = 0;
    for (size_t head = 0; head < queue.size(); ++head)
        for (int w : adj[queue[head]])
            if (dist[w] == -1) { dist[w] = dist[queue[head]] + 1; queue.push_back(w); }
    for (size_t v = 1; v < dist.size(); ++v)
        if (dist[v] > 0) --dist[v];                      // take the extra step away again
    return dist;
}
// [endregion]

// [region zero-one-bfs]
// 0-1 BFS: shortest distances when every edge costs 0 or 1. A free edge puts the node at the FRONT of the deque,
// a paid edge puts it at the BACK, so the deque always holds distances d and d + 1 only, in order.
struct Edge01 { int to, cost; };
vector<long long> zeroOneBfs(const vector<vector<Edge01>>& adj, int source) {
    const long long INF = LLONG_MAX;
    vector<long long> dist(adj.size(), INF);
    deque<int> dq = {source};
    dist[source] = 0;
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        for (Edge01 e : adj[v])
            if (dist[v] + e.cost < dist[e.to]) {          // strictly better: record it and queue the node again if needed
                dist[e.to] = dist[v] + e.cost;
                if (e.cost == 0) dq.push_front(e.to);
                else dq.push_back(e.to);
            }
    }
    return dist;
}
// [endregion]

// [region state-index]
// A state (row, column, extra) of a grid search, stored as one number so that dist can be an ordinary vector.
struct StateGrid {
    int h, w, extra;                                      // extra = number of values the extra part can take
    int id(int r, int c, int x) const { return (r * w + c) * extra + x; }
    int row(int s) const { return s / extra / w; }
    int col(int s) const { return s / extra % w; }
    int part(int s) const { return s % extra; }
    int size() const { return h * w * extra; }
};
// [endregion]

// [region cycle-undirected]
// Undirected graph: is there a cycle? Skip only the CABLE we came through (by its number), never "the parent room":
// two cables between the same pair of rooms form a cycle of length two.
struct Cable { int to, id; };
bool undirectedHasCycle(int v, int viaCable, const vector<vector<Cable>>& adj, vector<char>& seen) {
    seen[v] = 1;
    for (Cable c : adj[v]) {
        if (c.id == viaCable) continue;
        if (seen[c.to] || undirectedHasCycle(c.to, c.id, adj, seen)) return true;
    }
    return false;
}
// [endregion]

// [region cycle-directed]
// Directed graph, three colours: WHITE not visited, GREY on the path being walked, BLACK finished.
// An edge to a GREY node closes a cycle. An edge to a BLACK node cannot, because that node never reached a grey one.
enum Colour { WHITE, GREY, BLACK };
bool directedHasCycle(int v, const vector<vector<int>>& adj, vector<Colour>& colour) {
    colour[v] = GREY;
    for (int w : adj[v]) {
        if (colour[w] == GREY) return true;
        if (colour[w] == WHITE && directedHasCycle(w, adj, colour)) return true;
    }
    colour[v] = BLACK;
    return false;
}
// [endregion]

// [region find-cycle-directed]
// The same search, but it remembers who discovered whom (parent) and returns the cycle itself, in order, or an empty list.
vector<int> findDirectedCycle(int v, const vector<vector<int>>& adj, vector<Colour>& colour, vector<int>& parent) {
    colour[v] = GREY;
    for (int w : adj[v]) {
        if (colour[w] == GREY) {                          // found w -> ... -> v -> w
            vector<int> cycle;
            for (int x = v; x != w; x = parent[x]) cycle.push_back(x);
            cycle.push_back(w);
            reverse(cycle.begin(), cycle.end());           // now it reads w ... v, and v points back to w
            return cycle;
        }
        if (colour[w] == WHITE) {
            parent[w] = v;
            vector<int> inner = findDirectedCycle(w, adj, colour, parent);
            if (!inner.empty()) return inner;
        }
    }
    colour[v] = BLACK;
    return {};
}
// [endregion]

// [region find-cycle-undirected]
// Undirected version: a visited node reached through a different cable is an ancestor on the current path.
vector<int> findUndirectedCycle(int v, int viaCable, const vector<vector<Cable>>& adj, vector<int>& state, vector<int>& parent) {
    state[v] = 1;                                         // 1 = on the current path, 2 = finished
    for (Cable c : adj[v]) {
        if (c.id == viaCable) continue;
        if (state[c.to] == 1) {                           // back to an ancestor: the path from it down to v, plus this cable
            vector<int> cycle;
            for (int x = v; x != c.to; x = parent[x]) cycle.push_back(x);
            cycle.push_back(c.to);
            reverse(cycle.begin(), cycle.end());
            return cycle;
        }
        if (state[c.to] == 0) {
            parent[c.to] = v;
            vector<int> inner = findUndirectedCycle(c.to, c.id, adj, state, parent);
            if (!inner.empty()) return inner;
        }
    }
    state[v] = 2;
    return {};
}
// [endregion]

// [region functional-walk]
// Every node has exactly one arrow out (next[v]). Walk from `start`, remembering the step at which each node was first seen.
// The first node seen twice is where the tail ends and the loop begins.
struct Walk { int tail, loop; vector<int> loopNodes; };
Walk walkFrom(const vector<int>& next, int start) {
    vector<int> stepOf(next.size(), -1), order;
    int v = start;
    while (stepOf[v] == -1) { stepOf[v] = (int)order.size(); order.push_back(v); v = next[v]; }
    Walk w;
    w.tail = stepOf[v];                                   // steps before the first node of the loop
    w.loop = (int)order.size() - stepOf[v];
    w.loopNodes.assign(order.begin() + stepOf[v], order.end());
    return w;
}
// [endregion]

static mt19937_64 rng(2027);

static bool validCycleDirected(const vector<int>& cyc, const vector<vector<int>>& adj) {
    if (cyc.empty()) return false;
    for (size_t i = 0; i < cyc.size(); ++i) {
        int a = cyc[i], b = cyc[(i + 1) % cyc.size()];
        if (find(adj[a].begin(), adj[a].end(), b) == adj[a].end()) return false;
    }
    set<int> s(cyc.begin(), cyc.end());
    return s.size() == cyc.size();
}

int main() {
    // multi-source and super-source against separate searches from every source
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 9, m = rng() % 16;
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n; adj[a].push_back(b); adj[b].push_back(a); }
        vector<int> src;
        for (int v = 1; v <= n; ++v) if (rng() % 3 == 0) src.push_back(v);
        if (src.empty()) src.push_back(1);
        Nearest r = searchFromMany(adj, src);
        vector<int> sup = searchWithSuperSource(adj, src);
        for (int v = 1; v <= n; ++v) {
            int best = -1;
            for (int s : src) {
                vector<int> d(n + 1, -1), q = {s};
                d[s] = 0;
                for (size_t h = 0; h < q.size(); ++h) for (int w : adj[q[h]]) if (d[w] < 0) d[w] = d[q[h]] + 1, q.push_back(w);
                if (d[v] >= 0 && (best < 0 || d[v] < best)) best = d[v];
            }
            assert(r.dist[v] == best && sup[v] == best);
            if (best >= 0) assert(find(src.begin(), src.end(), r.owner[v]) != src.end());
        }
    }
    // 0-1 BFS against Bellman-Ford
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 8, m = rng() % 16;
        vector<vector<Edge01>> adj(n + 1);
        vector<array<int, 3>> e;
        for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n, c = rng() % 2; adj[a].push_back({b, c}); e.push_back({a, b, c}); }
        vector<long long> d = zeroOneBfs(adj, 1), bf(n + 1, LLONG_MAX);
        bf[1] = 0;
        for (int it = 0; it <= n; ++it) for (auto& x : e) if (bf[x[0]] != LLONG_MAX && bf[x[0]] + x[2] < bf[x[1]]) bf[x[1]] = bf[x[0]] + x[2];
        assert(d == bf);
    }
    // state index round trip
    {
        StateGrid g{3, 4, 5};
        set<int> ids;
        for (int r = 0; r < 3; ++r) for (int c = 0; c < 4; ++c) for (int x = 0; x < 5; ++x) {
            int s = g.id(r, c, x);
            assert(g.row(s) == r && g.col(s) == c && g.part(s) == x && s >= 0 && s < g.size());
            ids.insert(s);
        }
        assert((int)ids.size() == g.size());
    }
    // undirected cycles: against edge removal
    for (int t = 0; t < 800; ++t) {
        int n = 1 + rng() % 7, m = rng() % 9;
        vector<pair<int, int>> e;
        vector<vector<Cable>> adj(n + 1);
        for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n; e.push_back({a, b}); adj[a].push_back({b, i}); adj[b].push_back({a, i}); }
        bool plain = false;
        {
            vector<char> seen(n + 1, 0);
            for (int v = 1; v <= n && !plain; ++v) if (!seen[v]) plain = undirectedHasCycle(v, -1, adj, seen);
        }
        bool brute = false;
        for (int skip = 0; skip < m && !brute; ++skip) {
            vector<vector<int>> g(n + 1);
            for (int i = 0; i < m; ++i) if (i != skip) { g[e[i].first].push_back(e[i].second); g[e[i].second].push_back(e[i].first); }
            vector<char> seen(n + 1, 0);
            vector<int> st = {e[skip].first};
            seen[e[skip].first] = 1;
            while (!st.empty()) { int v = st.back(); st.pop_back(); for (int w : g[v]) if (!seen[w]) seen[w] = 1, st.push_back(w); }
            brute = seen[e[skip].second];
        }
        assert(plain == brute);
        vector<int> state(n + 1, 0), parent(n + 1, 0), cyc;
        for (int v = 1; v <= n && cyc.empty(); ++v) if (!state[v]) cyc = findUndirectedCycle(v, -1, adj, state, parent);
        assert(cyc.empty() == !brute);
        if (!cyc.empty()) {                                // consecutive rooms are joined by distinct cables, and the last joins back to the first
            set<int> used;
            size_t k = cyc.size();
            for (size_t i = 0; i < k; ++i) {
                int a = cyc[i], b = cyc[(i + 1) % k];
                bool ok = false;
                for (Cable c : adj[a]) if (c.to == b && !used.count(c.id)) { used.insert(c.id); ok = true; break; }
                assert(ok);
            }
            assert(set<int>(cyc.begin(), cyc.end()).size() == k);
        }
    }
    // directed cycles: against transitive closure
    for (int t = 0; t < 800; ++t) {
        int n = 1 + rng() % 7, m = rng() % 10;
        vector<vector<int>> adj(n + 1);
        vector<vector<char>> reach(n + 1, vector<char>(n + 1, 0));
        for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n; adj[a].push_back(b); reach[a][b] = 1; }
        for (int x = 1; x <= n; ++x) for (int a = 1; a <= n; ++a) for (int b = 1; b <= n; ++b) if (reach[a][x] && reach[x][b]) reach[a][b] = 1;
        bool brute = false;
        for (int v = 1; v <= n; ++v) brute |= reach[v][v];
        vector<Colour> colour(n + 1, WHITE), colour2(n + 1, WHITE);
        bool plain = false;
        for (int v = 1; v <= n && !plain; ++v) if (colour[v] == WHITE) plain = directedHasCycle(v, adj, colour);
        assert(plain == brute);
        vector<int> parent(n + 1, 0), cyc;
        for (int v = 1; v <= n && cyc.empty(); ++v) if (colour2[v] == WHITE) cyc = findDirectedCycle(v, adj, colour2, parent);
        assert(cyc.empty() == !brute);
        if (!cyc.empty()) assert(validCycleDirected(cyc, adj));
    }
    // functional walk against plain stepping
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 9;
        vector<int> next(n + 1);
        for (int v = 1; v <= n; ++v) next[v] = 1 + rng() % n;
        int s = 1 + rng() % n;
        Walk w = walkFrom(next, s);
        int x = s;
        for (int i = 0; i < 3 * n; ++i) x = next[x];       // far inside the loop
        int len = 1;
        for (int y = next[x]; y != x; y = next[y]) ++len;
        assert(w.loop == len && (int)w.loopNodes.size() == len);
        int tail = 0;
        for (int y = s; ; y = next[y]) { bool inLoop = find(w.loopNodes.begin(), w.loopNodes.end(), y) != w.loopNodes.end(); if (inLoop) break; ++tail; }
        assert(w.tail == tail);
        for (size_t i = 0; i < w.loopNodes.size(); ++i) assert(next[w.loopNodes[i]] == w.loopNodes[(i + 1) % w.loopNodes.size()]);
    }
    puts("snippets ok");
}
