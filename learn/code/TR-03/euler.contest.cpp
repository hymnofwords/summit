#include <bits/stdc++.h>
using namespace std;
struct EulerLca {
    vector<int> first;
    vector<vector<pair<int, int>>> sp;             // sp[j][i] = shallowest (depth, node) in a block of 2^j
    EulerLca(int n, const vector<vector<int>>& g) : first(n + 1) {
        vector<pair<int, int>> tour;
        vector<int> depth(n + 1), parent(n + 1), nxt(n + 1);
        vector<int> stack = {1};
        while (!stack.empty()) {                   // walk the tree without recursion
            int v = stack.back();
            if (nxt[v] == 0) first[v] = tour.size();
            tour.push_back({depth[v], v});
            while (nxt[v] < (int)g[v].size() && g[v][nxt[v]] == parent[v]) ++nxt[v];
            if (nxt[v] == (int)g[v].size()) { stack.pop_back(); continue; }
            int to = g[v][nxt[v]++];
            parent[to] = v, depth[to] = depth[v] + 1;
            stack.push_back(to);
        }
        sp.push_back(tour);
        for (int j = 1; (1 << j) <= (int)tour.size(); ++j) {
            sp.emplace_back(tour.size() - (1 << j) + 1);
            for (size_t i = 0; i < sp[j].size(); ++i) sp[j][i] = min(sp[j - 1][i], sp[j - 1][i + (1 << (j - 1))]);
        }
    }
    int lca(int a, int b) const {
        int l = first[a], r = first[b];
        if (l > r) swap(l, r);
        int j = __lg(r - l + 1);                   // two blocks of 2^j cover [l, r]
        return min(sp[j][l], sp[j][r - (1 << j) + 1]).second;
    }
};
int main() {
    int n, q;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) { int a, b; cin >> a >> b; g[a].push_back(b); g[b].push_back(a); }
    EulerLca e(n, g);
    cin >> q;
    // [region snippet]
    while (q--) {
        int a, b; cin >> a >> b;
        cout << e.lca(a, b) << "\n";
    }
    // [endregion]
}
