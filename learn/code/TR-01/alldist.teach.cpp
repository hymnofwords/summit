// Sum of all distances, teaching version.
// Input: n, then the n - 1 edges of a tree. Output: the sum of dist(u, v) over all pairs u < v.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long sumOfDistances(int n, const vector<vector<int>>& adj) {
    vector<int> parent(n + 1, 0), order;
    vector<int> stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; stack.push_back(w); }
    }
    vector<long long> size(n + 1, 1);
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
    long long total = 0;
    for (int v = 2; v <= n; ++v)                           // the edge above v is used by size[v] * (n - size[v]) pairs
        total += size[v] * (n - size[v]);
    return total;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    cout << sumOfDistances(n, adj) << "\n";
}
