#include <bits/stdc++.h>
using namespace std;
// Building adjacency lists for a small undirected graph, one edge at a time.
int main() {
    int n = 5;
    vector<pair<int, int>> edges = {{1, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}};
    vector<vector<int>> adj(n + 1);
    printf("| edge read | list of 1 | list of 2 | list of 3 | list of 4 | list of 5 |\n|:---:|:---|:---|:---|:---|:---|\n");
    for (auto [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
        printf("| %d-%d |", u, v);
        for (int x = 1; x <= n; ++x) {
            string s = "[";
            for (size_t i = 0; i < adj[x].size(); ++i) s += (i ? "," : "") + to_string(adj[x][i]);
            printf(" %s] |", s.c_str());
        }
        printf("\n");
    }
    int total = 0;
    for (int x = 1; x <= n; ++x) total += adj[x].size();
    printf("\nEach edge is written twice, so the lists hold %d entries for %d edges.\n", total, (int)edges.size());
    printf("To visit the neighbours of node 3: read its list, which is %d entries long.\n", (int)adj[3].size());
}
