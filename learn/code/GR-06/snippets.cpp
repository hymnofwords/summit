// Snippets for GR-06 (DAGs and topological order). Every region is shown in an article; main() checks them with asserts.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <queue>
#include <vector>
using namespace std;

const long long MOD = 998244353;

// [region kahn]
// Kahn's algorithm. after[u] lists the tasks that must come after u. Returns the tasks in a valid order.
// If the requirements contain a cycle, the result is shorter than n: the tasks on the cycle (and after it) never appear.
vector<int> kahnOrder(int n, const vector<vector<int>>& after) {
    vector<int> waiting(n + 1, 0);                          // waiting[v] = requirements of v not yet met (its in-degree)
    for (int u = 1; u <= n; ++u)
        for (int v : after[u]) ++waiting[v];
    vector<int> order;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) order.push_back(v);            // nothing to wait for
    for (size_t i = 0; i < order.size(); ++i)               // the vector doubles as the queue
        for (int v : after[order[i]])
            if (--waiting[v] == 0) order.push_back(v);      // its last requirement was just met
    return order;
}
// [endregion]

// [region waves]
// The same idea in rounds: wave 1 has no requirements; wave k + 1 holds what is released by waves 1..k.
vector<vector<int>> kahnWaves(int n, const vector<vector<int>>& after) {
    vector<int> waiting(n + 1, 0);
    for (int u = 1; u <= n; ++u)
        for (int v : after[u]) ++waiting[v];
    vector<vector<int>> waves;
    vector<int> current;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) current.push_back(v);
    while (!current.empty()) {
        waves.push_back(current);
        vector<int> next;
        for (int u : current)
            for (int v : after[u])
                if (--waiting[v] == 0) next.push_back(v);
        current = next;
    }
    return waves;
}
// [endregion]

// [region dfs-order]
// Depth-first search with an explicit stack. A task is "finished" when everything after it is finished.
// Reading the finishing list backwards gives a valid order (when there is no cycle).
vector<int> dfsOrder(int n, const vector<vector<int>>& after) {
    vector<int> finished, next(n + 1, 0);                   // next[u] = how many edges of u have been tried
    vector<bool> seen(n + 1, false);
    for (int start = 1; start <= n; ++start) {
        if (seen[start]) continue;
        vector<int> stack = {start};
        seen[start] = true;
        while (!stack.empty()) {
            int u = stack.back();
            if (next[u] < (int)after[u].size()) {
                int v = after[u][next[u]++];
                if (!seen[v]) seen[v] = true, stack.push_back(v);
            } else {
                finished.push_back(u);
                stack.pop_back();
            }
        }
    }
    reverse(finished.begin(), finished.end());
    return finished;
}
// [endregion]

// [region dfs-cycle]
// Depth-first search with three colours: 0 = untouched, 1 = on the current path, 2 = finished.
// Meeting a task of colour 1 closes a cycle. Returns the cycle (first task repeated at the end), or an empty vector.
vector<int> findCycle(int n, const vector<vector<int>>& after) {
    vector<int> colour(n + 1, 0), next(n + 1, 0);
    for (int start = 1; start <= n; ++start) {
        if (colour[start] != 0) continue;
        vector<int> path = {start};                         // the tasks of colour 1, from the start of the search to here
        colour[start] = 1;
        while (!path.empty()) {
            int u = path.back();
            if (next[u] < (int)after[u].size()) {
                int v = after[u][next[u]++];
                if (colour[v] == 1) {                       // v is still on the path: the part of the path from v to u closes a cycle
                    vector<int> cycle(find(path.begin(), path.end(), v), path.end());
                    cycle.push_back(v);
                    return cycle;
                }
                if (colour[v] == 0) colour[v] = 1, path.push_back(v);
            } else {
                colour[u] = 2;
                path.pop_back();
            }
        }
    }
    return {};
}
// [endregion]

// [region dp-longest]
// Longest chain by total duration. order must list every task after its requirements.
// finish[v] = the earliest time task v can be finished when it starts as soon as all its requirements are done.
vector<long long> earliestFinish(int n, const vector<long long>& days, const vector<vector<int>>& after, const vector<int>& order) {
    vector<long long> start(n + 1, 0), finish(n + 1, 0);
    for (int u : order) {
        finish[u] = start[u] + days[u];                     // start[u] already holds the latest finish among its requirements
        for (int v : after[u]) start[v] = max(start[v], finish[u]);
    }
    return finish;
}
// [endregion]

// [region dp-count]
// Number of routes from town 1 to every town, modulo MOD. order must list every town after the towns that fly to it.
vector<long long> countRoutes(int n, const vector<vector<int>>& out, const vector<int>& order) {
    vector<long long> ways(n + 1, 0);
    ways[1] = 1;                                            // the empty route
    for (int u : order)
        for (int v : out[u]) ways[v] = (ways[v] + ways[u]) % MOD;
    return ways;
}
// [endregion]

// [region blocked]
// The tasks that Kahn's algorithm never reached: they lie on a cycle, or wait for something that does.
vector<int> blockedTasks(int n, const vector<int>& order) {
    vector<bool> done(n + 1, false);
    for (int v : order) done[v] = true;
    vector<int> blocked;
    for (int v = 1; v <= n; ++v)
        if (!done[v]) blocked.push_back(v);
    return blocked;
}
// [endregion]

static vector<vector<int>> build(int n, const vector<pair<int, int>>& e) {
    vector<vector<int>> g(n + 1);
    for (auto [a, b] : e) g[a].push_back(b);
    return g;
}

int main() {
    vector<pair<int, int>> dag = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {6, 7}, {5, 7}};
    auto g = build(7, dag);

    vector<int> order = kahnOrder(7, g);
    assert((order == vector<int>{1, 2, 3, 4, 5, 6, 7}));
    vector<int> pos(8);
    for (int i = 0; i < 7; ++i) pos[order[i]] = i;
    for (auto [a, b] : dag) assert(pos[a] < pos[b]);

    auto waves = kahnWaves(7, g);
    assert(waves.size() == 5);
    assert((waves[1] == vector<int>{2, 3}) && (waves[2] == vector<int>{4, 5}));

    assert((dfsOrder(7, g) == vector<int>{1, 3, 5, 2, 4, 6, 7}));
    assert(findCycle(7, g).empty());

    vector<long long> days = {0, 2, 3, 1, 4, 2, 1, 2};
    auto fin = earliestFinish(7, days, g, order);
    assert(fin[7] == 12 && fin[4] == 9 && fin[6] == 10);

    auto ways = countRoutes(7, g, order);
    assert(ways[7] == 4 && ways[4] == 2 && ways[6] == 3);

    auto cyc = dag;
    cyc.insert(cyc.begin() + 7, {6, 3});                    // the clash arrives as the eighth requirement
    auto h = build(7, cyc);
    vector<int> partial = kahnOrder(7, h);
    assert((partial == vector<int>{1, 2}));
    assert((blockedTasks(7, partial) == vector<int>{3, 4, 5, 6, 7}));
    vector<int> c = findCycle(7, h);
    assert(c.size() >= 3 && c.front() == c.back());
    for (size_t i = 0; i + 1 < c.size(); ++i) assert(find(h[c[i]].begin(), h[c[i]].end(), c[i + 1]) != h[c[i]].end());
    puts("snippets ok");
}
