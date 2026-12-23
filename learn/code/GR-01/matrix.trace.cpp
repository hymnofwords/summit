#include <bits/stdc++.h>
using namespace std;
// The adjacency matrix of the same graph, with row sums.
int main() {
    int n = 5;
    vector<pair<int, int>> edges = {{1, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}};
    vector<vector<int>> a(n + 1, vector<int>(n + 1, 0));
    for (auto [u, v] : edges) a[u][v] = a[v][u] = 1;
    printf("| | 1 | 2 | 3 | 4 | 5 | row sum |\n|:---:|:---:|:---:|:---:|:---:|:---:|---:|\n");
    for (int u = 1; u <= n; ++u) {
        printf("| **%d** |", u);
        int s = 0;
        for (int v = 1; v <= n; ++v) { printf(" %d |", a[u][v]); s += a[u][v]; }
        printf(" %d |\n", s);
    }
    printf("\nThe table equals its mirror image across the diagonal (an undirected graph) and the diagonal is all zeros (no loops).\n");
    printf("Is there an edge 3-5? Look at row 3, column 5: %d. Is there an edge 4-5? Row 4, column 5: %d.\n", a[3][5], a[4][5]);
}
