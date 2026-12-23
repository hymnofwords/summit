// Most even cut, teaching version.
// Input: n >= 2, then the n - 1 edges of a tree. Cutting one edge splits the tree into two parts of a and n - a nodes.
// Output: the smallest possible |n - 2a| over all edges.
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
int mostEvenCut(int n, const vector<vector<int>>& adj) {
    vector<int> parent(n + 1, 0), order;
    vector<int> stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; stack.push_back(w); }
    }
    vector<int> size(n + 1, 1);
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
    int best = n;
    for (int v = 2; v <= n; ++v)                           // cutting the edge above v leaves size[v] on one side
        best = min(best, abs(n - 2 * size[v]));
    return best;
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
    cout << mostEvenCut(n, adj) << "\n";
}
