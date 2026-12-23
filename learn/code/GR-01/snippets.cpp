// Snippets for GR-01. Each region is shown in an article section; main checks every one on a small graph.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region degree-count]
// Degrees from an edge list; a loop adds 2. The sum of all degrees is always twice the number of edges.
vector<int> degrees(int n, const vector<pair<int, int>>& edges) {
    vector<int> degree(n + 1, 0);
    for (auto [u, v] : edges) { ++degree[u]; ++degree[v]; }
    return degree;
}
// [endregion]

// [region adj-list]
// Adjacency lists: adj[v] holds every neighbour of v. For a weighted graph store (neighbour, weight) pairs.
// An undirected edge is stored twice, once at each end; a directed edge only at its tail.
vector<vector<pair<int, int>>> buildLists(int n, const vector<array<int, 3>>& edges, bool directed) {
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto [u, v, w] : edges) {
        adj[u].push_back({v, w});
        if (!directed) adj[v].push_back({u, w});
    }
    return adj;
}
// [endregion]

// [region adj-matrix]
// Adjacency matrix: cell [u][v] says whether the edge u -> v exists (or holds its weight, with a value such as -1 for "no edge").
// Fine up to a few thousand nodes: n * n cells of memory. Edge test in O(1), "list the neighbours" in O(n).
vector<vector<char>> buildMatrix(int n, const vector<pair<int, int>>& edges) {
    vector<vector<char>> a(n + 1, vector<char>(n + 1, 0));
    for (auto [u, v] : edges) a[u][v] = a[v][u] = 1;
    return a;
}
// [endregion]

// [region edge-list]
// Edge list: just the edges, in any order. Sorting by weight is one line; no neighbour lookup is possible without more work.
struct Edge { int u, v, w; };
vector<Edge> sortedByWeight(vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    return edges;
}
// [endregion]

// [region neighbour-fn]
// Implicit graphs: nothing is stored; a function produces the neighbours of a state when asked.
// A grid cell has up to four neighbours; the direction arrays and the bounds test replace a list.
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
vector<pair<int, int>> gridNeighbours(const vector<string>& grid, int r, int c) {
    vector<pair<int, int>> out;
    for (int d = 0; d < 4; ++d) {
        int nr = r + DR[d], nc = c + DC[d];
        if (nr < 0 || nr >= (int)grid.size() || nc < 0 || nc >= (int)grid[0].size() || grid[nr][nc] == '#') continue;
        out.push_back({nr, nc});
    }
    return out;
}
// [endregion]

// [region read-graph]
// Reading a graph: the nodes of the statement are 1..n. Either keep arrays of size n + 1 and use the numbers as they are,
// or subtract one when reading. Pick one rule and apply it to every read, including the queries.
vector<vector<int>> readGraph(istream& in, bool directed) {
    int n, m;
    in >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        in >> u >> v;
        adj[u].push_back(v);
        if (!directed) adj[v].push_back(u);
    }
    return adj;
}
// [endregion]

int main() {
    vector<pair<int, int>> e = {{1, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 4}};
    vector<int> d = degrees(4, e);
    assert(d[1] == 2 && d[2] == 2 && d[3] == 3 && d[4] == 3);
    assert(accumulate(d.begin(), d.end(), 0) == 2 * (int)e.size());

    vector<array<int, 3>> we = {{1, 2, 5}, {1, 3, 7}, {2, 3, 1}};
    auto adj = buildLists(3, we, false);
    assert(adj[1].size() == 2 && adj[3].size() == 2 && adj[2][0] == make_pair(1, 5));
    auto dir = buildLists(3, we, true);
    assert(dir[1].size() == 2 && dir[3].empty());

    auto a = buildMatrix(4, {{1, 2}, {2, 3}});
    assert(a[1][2] && a[2][1] && a[3][2] && !a[1][3]);

    auto sorted = sortedByWeight({{1, 2, 9}, {2, 3, 4}, {1, 3, 6}});
    assert(sorted[0].w == 4 && sorted[2].w == 9);

    vector<string> grid = {"..#", "...", "#.."};
    auto nb = gridNeighbours(grid, 1, 1);
    assert(nb.size() == 4);
    assert(gridNeighbours(grid, 0, 0).size() == 2);        // right and down; up and left are outside
    assert(gridNeighbours(grid, 0, 1).size() == 2);        // down and left; right is a wall, up is outside

    istringstream in("4 3\n1 2\n2 3\n3 3\n");
    auto g = readGraph(in, false);
    assert(g[3].size() == 3 && g[1].size() == 1);           // the loop 3 3 is stored twice
    istringstream in2("3 2\n1 2\n2 3\n");
    auto h = readGraph(in2, true);
    assert(h[3].empty() && h[1].size() == 1);
    puts("snippets ok");
}
