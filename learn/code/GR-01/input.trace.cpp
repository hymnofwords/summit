#include <bits/stdc++.h>
using namespace std;
// Reading three small graphs from one input: what is stored for each, and what must be cleared in between.
int main() {
    string input = "3\n3 2\n1 2\n2 3\n2 1\n1 1\n4 0\n";
    istringstream in(input);
    int T; in >> T;
    printf("input: `3`, then graphs `3 2 / 1 2 / 2 3`, `2 1 / 1 1`, `4 0`\n\n| graph | n | m | edges read | degree array after reading (positions 1..n) | largest | how many |\n|---:|---:|---:|:---|:---|---:|---:|\n");
    for (int t = 1; t <= T; ++t) {
        int n, m; in >> n >> m;
        vector<int> degree(n + 1, 0);
        string edges;
        for (int i = 0; i < m; ++i) { int u, v; in >> u >> v; ++degree[u]; ++degree[v]; edges += (edges.empty() ? "" : ", ") + to_string(u) + "-" + to_string(v); }
        string d;
        for (int v = 1; v <= n; ++v) d += (v > 1 ? " " : "") + to_string(degree[v]);
        int best = *max_element(degree.begin() + 1, degree.end());
        printf("| %d | %d | %d | %s | %s | %d | %d |\n", t, n, m, edges.empty() ? "none" : edges.c_str(), d.c_str(), best, (int)count(degree.begin() + 1, degree.end(), best));
    }
    printf("\nThe loop 1-1 in graph 2 adds 2 to the degree of node 1. Every graph starts from a fresh array of zeros: nothing is left from the graph before it.\n");
}
