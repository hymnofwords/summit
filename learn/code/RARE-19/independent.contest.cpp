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
// chordal graphs only: a largest set of vertices with no edge inside it
vector<int> independentSet(const vector<vector<int>>& g) {
    auto order = searchOrder(g);
    vector<char> blocked(g.size(), 0);
    vector<int> chosen;
    for (int i = (int)order.size() - 1; i >= 0; --i) {  // elimination order: search order reversed
        int v = order[i];
        if (blocked[v]) continue;
        chosen.push_back(v);
        for (int to : g[v]) blocked[to] = 1;
    }
    return chosen;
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
    cout << independentSet(g).size() << "\n";
}
