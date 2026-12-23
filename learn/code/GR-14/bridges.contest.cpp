#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// fewest edges to add so that no single edge removal disconnects a connected graph: (leaves + 1) / 2
int edgesToAdd(int n, const vector<pair<int, int>>& edges) {
    vector<vector<pair<int, int>>> g(n);
    for (int i = 0; i < (int)edges.size(); ++i) {
        g[edges[i].first].push_back({edges[i].second, i});
        g[edges[i].second].push_back({edges[i].first, i});
    }
    vector<int> in(n, -1), low(n);
    vector<char> bridge(edges.size(), 0), seen(n, 0);
    int timer = 0;
    function<void(int, int)> dfs = [&](int v, int from) {
        in[v] = low[v] = timer++;
        for (auto [to, id] : g[v]) {
            if (id == from) continue;
            if (in[to] < 0) {
                dfs(to, id);
                low[v] = min(low[v], low[to]);
                if (low[to] > in[v]) bridge[id] = 1;
            } else low[v] = min(low[v], in[to]);
        }
    };
    dfs(0, -1);
    int leaves = 0, pieces = 0;
    for (int v = 0; v < n; ++v) {
        if (seen[v]) continue;
        ++pieces;
        int degree = 0;
        vector<int> stack{v};
        seen[v] = 1;
        while (!stack.empty()) {
            int x = stack.back();
            stack.pop_back();
            for (auto [to, id] : g[x]) {
                if (bridge[id]) ++degree;
                else if (!seen[to]) seen[to] = 1, stack.push_back(to);
            }
        }
        leaves += degree == 1;
    }
    return pieces == 1 ? 0 : (leaves + 1) / 2;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    cout << edgesToAdd(n, e) << "\n";
}
