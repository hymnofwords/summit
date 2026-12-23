// Safe towns, teaching version: a town's farthest town is one of the two ends of a longest path.
// Input: n and k, then n - 1 lines a b.
// Output: how many towns have every other town within k roads.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// Distances from `from` to every town, by breadth-first search.
vector<int> distances(int from, const vector<vector<int>>& g) {
    vector<int> dist(g.size(), -1);
    vector<int> q = {from};
    dist[from] = 0;
    for (size_t i = 0; i < q.size(); ++i)
        for (int v : g[q[i]])
            if (dist[v] < 0) dist[v] = dist[q[i]] + 1, q.push_back(v);
    return dist;
}

int countSafe(int n, int k, const vector<vector<int>>& g) {
    auto far = [&](const vector<int>& d) { return (int)(max_element(d.begin() + 1, d.end()) - d.begin()); };
    int a = far(distances(1, g));                           // one end of a longest path
    vector<int> da = distances(a, g);
    int b = far(da);                                        // the other end
    vector<int> db = distances(b, g);
    int safe = 0;
    for (int v = 1; v <= n; ++v)
        if (max(da[v], db[v]) <= k) ++safe;                 // the farthest town from v is a or b
    return safe;
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << countSafe(n, k, g) << "\n";
}
