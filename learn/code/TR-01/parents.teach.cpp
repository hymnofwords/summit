// Parents from an edge list, teaching version.
// Input: n, then the n - 1 edges of a tree. Output: p_2 .. p_n, the parent of each node when the tree is rooted at node 1.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
vector<int> parentsFrom(int n, const vector<vector<int>>& adj) {
    vector<int> parent(n + 1, 0);                          // the root keeps parent 0
    vector<int> stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int w : adj[v]) {
            if (w == parent[v]) continue;                  // the only neighbour already seen is the one we came from
            parent[w] = v;
            stack.push_back(w);
        }
    }
    return parent;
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
    vector<int> parent = parentsFrom(n, adj);
    for (int v = 2; v <= n; ++v) cout << parent[v] << (v < n ? " " : "");
    cout << "\n";
}
