// Snippets for GR-02. Each region is shown in an article section; main checks every one on a small graph.
#include <bits/stdc++.h>
using namespace std;

// [region dfs-recursive]
// Recursive depth-first search: go as deep as possible along one road, then come back and try the next.
// Marking on entry is what stops a cycle from sending the search round and round.
void dfs(int v, const vector<vector<int>>& adj, vector<char>& seen) {
    seen[v] = 1;
    for (int w : adj[v])
        if (!seen[w]) dfs(w, adj, seen);
}
// [endregion]

// [region dfs-iterative]
// The same search with an explicit stack: no recursion limit, and the stack holds the nodes still to be explored.
vector<char> reachableFrom(int start, const vector<vector<int>>& adj) {
    vector<char> seen(adj.size(), 0);
    vector<int> stack = {start};
    seen[start] = 1;                                  // mark when pushed, so no node is pushed twice
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int w : adj[v])
            if (!seen[w]) { seen[w] = 1; stack.push_back(w); }
    }
    return seen;
}
// [endregion]

// [region components]
// Components: start a fresh search from every node that has no label yet. label[v] is the number of v's component.
vector<int> componentLabels(const vector<vector<int>>& adj, int& count) {
    int n = (int)adj.size() - 1;
    vector<int> label(n + 1, 0);
    count = 0;
    for (int s = 1; s <= n; ++s) {
        if (label[s]) continue;
        label[s] = ++count;
        vector<int> stack = {s};
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int w : adj[v])
                if (!label[w]) { label[w] = count; stack.push_back(w); }
        }
    }
    return label;
}
// [endregion]

// [region flood-fill]
// Flood fill on a grid: the neighbours of a cell are computed from direction arrays, never stored.
// Returns the number of cells that were changed from `from` to `to` starting at (r, c).
int floodFill(vector<string>& g, int r, int c, char from, char to) {
    if (g[r][c] != from) return 0;
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    int h = (int)g.size(), w = (int)g[0].size(), cells = 0;
    vector<pair<int, int>> stack = {{r, c}};
    g[r][c] = to;                                     // the grid itself records which cells are done
    while (!stack.empty()) {
        auto [cr, cc] = stack.back();
        stack.pop_back();
        ++cells;
        for (int d = 0; d < 4; ++d) {
            int nr = cr + DR[d], nc = cc + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] != from) continue;
            g[nr][nc] = to;
            stack.push_back({nr, nc});
        }
    }
    return cells;
}
// [endregion]

// [region bfs-distances]
// Breadth-first search: the queue holds nodes in order of distance, so the first visit is the shortest.
vector<int> bfsDistances(const vector<vector<int>>& adj, int source) {
    vector<int> dist(adj.size(), -1), queue = {source};
    dist[source] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        for (int w : adj[v])
            if (dist[w] == -1) { dist[w] = dist[v] + 1; queue.push_back(w); }
    }
    return dist;
}
// [endregion]

// [region path-rebuild]
// Parent links: remember who discovered each node, then walk back from the target and reverse.
vector<int> bfsPath(const vector<vector<int>>& adj, int source, int target) {
    vector<int> parent(adj.size(), 0), queue = {source};
    parent[source] = source;                          // the source is its own parent; 0 means "not found"
    for (size_t head = 0; head < queue.size() && !parent[target]; ++head)
        for (int w : adj[queue[head]])
            if (!parent[w]) { parent[w] = queue[head]; queue.push_back(w); }
    if (!parent[target]) return {};
    vector<int> path;
    for (int v = target; v != source; v = parent[v]) path.push_back(v);
    path.push_back(source);
    reverse(path.begin(), path.end());
    return path;
}
// [endregion]

// [region two-colour]
// Two colours: give each node the opposite colour of the node that found it; a clash means an odd cycle.
bool twoColour(const vector<vector<int>>& adj, vector<int>& colour) {
    int n = (int)adj.size() - 1;
    colour.assign(n + 1, -1);
    for (int s = 1; s <= n; ++s) {
        if (colour[s] != -1) continue;
        colour[s] = 0;
        vector<int> queue = {s};
        for (size_t head = 0; head < queue.size(); ++head) {
            int v = queue[head];
            for (int w : adj[v]) {
                if (colour[w] == -1) { colour[w] = colour[v] ^ 1; queue.push_back(w); }
                else if (colour[w] == colour[v]) return false;
            }
        }
    }
    return true;
}
// [endregion]

int main() {
    // 1-2, 2-3, 3-1, 4-5, 6 alone
    vector<vector<int>> adj(7);
    auto edge = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
    edge(1, 2); edge(2, 3); edge(3, 1); edge(4, 5);
    vector<char> seen(7, 0);
    dfs(1, adj, seen);
    assert(seen[1] && seen[2] && seen[3] && !seen[4] && !seen[6]);
    auto reach = reachableFrom(4, adj);
    assert(reach[4] && reach[5] && !reach[1]);
    int count = 0;
    auto label = componentLabels(adj, count);
    assert(count == 3 && label[1] == label[3] && label[4] == label[5] && label[6] != label[1]);

    vector<string> g = {"..#.", "..#.", "####", ".#.."};
    assert(floodFill(g, 0, 0, '.', 'x') == 4);
    assert(g[0] == "xx#." && g[3] == ".#..");
    assert(floodFill(g, 0, 0, '.', 'y') == 0);          // already filled: nothing to do
    assert(floodFill(g, 0, 3, '.', 'z') == 2);

    vector<vector<int>> path(6);                          // 1-2-3-4-5 and a shortcut 1-4
    auto pe = [&](int a, int b) { path[a].push_back(b); path[b].push_back(a); };
    pe(1, 2); pe(2, 3); pe(3, 4); pe(4, 5); pe(1, 4);
    auto d = bfsDistances(path, 1);
    assert(d[4] == 1 && d[5] == 2 && d[3] == 2 && d[1] == 0);
    auto p = bfsPath(path, 1, 5);
    assert((p == vector<int>{1, 4, 5}));
    assert(bfsPath(adj, 1, 4).empty());

    vector<int> colour;
    assert(!twoColour(adj, colour));                      // the triangle 1-2-3 is an odd cycle
    vector<vector<int>> square(5);
    auto se = [&](int a, int b) { square[a].push_back(b); square[b].push_back(a); };
    se(1, 2); se(2, 3); se(3, 4); se(4, 1);
    assert(twoColour(square, colour) && colour[1] == colour[3] && colour[1] != colour[2]);
    puts("snippets ok");
}
