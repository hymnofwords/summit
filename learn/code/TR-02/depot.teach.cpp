// Warehouse, teaching version: the smallest total distance from one town to all the other towns.
// Input: n, then n - 1 lines a b.
// Output: the smallest, over all towns v, of the sum of the distances from v to every town.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long bestTotal(int n, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), order = {1}, depth(n + 1, 0), size(n + 1, 1);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], depth[v] = depth[order[i]] + 1, order.push_back(v);
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
    vector<long long> total(n + 1, 0);
    for (int v = 1; v <= n; ++v) total[1] += depth[v];      // total distance from the root, found directly
    long long best = total[1];
    for (int i = 1; i < n; ++i) {                           // parents come before children in `order`
        int v = order[i], p = parent[v];
        // Stepping from p to v: the size[v] towns below v get one road nearer, the other n - size[v] towns one road further.
        total[v] = total[p] + n - 2 * size[v];
        best = min(best, total[v]);
    }
    return best;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << bestTotal(n, g) << "\n";
}
