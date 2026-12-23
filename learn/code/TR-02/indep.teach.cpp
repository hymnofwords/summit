// Best crowd, teaching version: choose towns with no two joined by a road, with the largest total value.
// Input: n, then n values, then n - 1 lines a b.
// Output: the largest total value.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// take[v] = best total inside the subtree of v when v IS chosen; skip[v] = best total when v is NOT chosen.
long long bestCrowd(int n, const vector<long long>& value, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), order = {1};
    for (size_t i = 0; i < order.size(); ++i)               // order lists every town after its parent
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);
    vector<long long> take(n + 1), skip(n + 1, 0);
    for (int v = 1; v <= n; ++v) take[v] = value[v];
    for (int i = n - 1; i >= 0; --i) {                      // children before parents
        int v = order[i], p = parent[v];
        if (p == 0) continue;
        take[p] += skip[v];                                 // p chosen: a child must be skipped
        skip[p] += max(take[v], skip[v]);                   // p skipped: a child may go either way
    }
    return max(take[1], skip[1]);
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> value(n + 1);
    for (int v = 1; v <= n; ++v) cin >> value[v];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << bestCrowd(n, value, g) << "\n";
}
