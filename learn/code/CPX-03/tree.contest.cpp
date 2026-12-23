#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// largest total weight of vertices with no edge between two of them, on a tree
long long bestOnTree(const vector<long long>& weight, const vector<pair<int, int>>& edges) {
    int n = weight.size();
    vector<vector<int>> g(n);
    for (auto [a, b] : edges) g[a].push_back(b), g[b].push_back(a);
    vector<int> order{0}, parent(n, -1);
    for (int i = 0; i < n; ++i)                 // breadth first: parents come before children
        for (int u : g[order[i]])
            if (u != parent[order[i]]) parent[u] = order[i], order.push_back(u);
    vector<long long> take(weight), skip(n, 0);
    for (int i = n - 1; i > 0; --i) {
        int v = order[i], p = parent[v];
        take[p] += skip[v];                      // parent taken: child must be left out
        skip[p] += max(take[v], skip[v]);        // parent left out: child is free
    }
    return max(take[0], skip[0]);
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<long long> w(n);
    for (auto& x : w) cin >> x;
    vector<pair<int, int>> e(n - 1);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    cout << bestOnTree(w, e) << "\n";
}
