#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// maximum cardinality search: always visit the vertex with the most visited neighbours
vector<int> searchOrder(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> weight(n, 0), order;
    vector<char> done(n, 0);
    set<pair<int, int>> waiting;                        // {visited neighbours, vertex}
    for (int v = 0; v < n; ++v) waiting.insert({0, v});
    while (!waiting.empty()) {
        int v = waiting.rbegin()->second;
        waiting.erase({weight[v], v});
        done[v] = 1;
        order.push_back(v);
        for (int to : g[v])
            if (!done[to]) {
                waiting.erase({weight[to], to});
                waiting.insert({++weight[to], to});
            }
    }
    return order;
}
// for every vertex, its neighbours that were visited before it, latest one first
vector<vector<int>> earlierNeighbours(const vector<vector<int>>& g, const vector<int>& order) {
    vector<int> position(g.size());
    for (int i = 0; i < (int)order.size(); ++i) position[order[i]] = i;
    vector<vector<int>> earlier(g.size());
    for (int v : order)
        for (int to : g[v]) earlier[to].push_back(v);   // v is visited after everything pushed before it
    for (int v = 0; v < (int)g.size(); ++v) {
        vector<int> kept;
        for (int u : earlier[v])
            if (position[u] < position[v]) kept.push_back(u);
        reverse(kept.begin(), kept.end());
        earlier[v] = kept;
    }
    return earlier;
}
// true if the earlier neighbours of every vertex are pairwise joined
bool isChordal(const vector<vector<int>>& g) {
    auto order = searchOrder(g);
    auto earlier = earlierNeighbours(g, order);
    vector<set<int>> joined(g.size());
    for (int v = 0; v < (int)g.size(); ++v) joined[v].insert(g[v].begin(), g[v].end());
    for (int v = 0; v < (int)g.size(); ++v) {
        if (earlier[v].empty()) continue;
        int parent = earlier[v][0];                     // the latest of the earlier neighbours
        for (size_t i = 1; i < earlier[v].size(); ++i)
            if (!joined[parent].count(earlier[v][i])) return false;
    }
    return true;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a - 1].push_back(b - 1);
        g[b - 1].push_back(a - 1);
    }
    cout << (isChordal(g) ? "YES" : "NO") << "\n";
}
