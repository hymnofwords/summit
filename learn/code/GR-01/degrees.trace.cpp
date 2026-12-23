#include <bits/stdc++.h>
using namespace std;
// Reading the edges of a small graph one at a time and keeping the degrees: the sum is always twice the edges so far.
int main() {
    int n = 5;
    vector<pair<int, int>> edges = {{1, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 2}};
    vector<int> degree(n + 1, 0);
    printf("5 nodes, 5 edges; the last one, 2-2, is a loop\n\n");
    printf("| edge read | degree of 1 | 2 | 3 | 4 | 5 | sum of degrees | 2 x edges so far |\n|:---:|---:|---:|---:|---:|---:|---:|---:|\n");
    int sum = 0;
    for (size_t i = 0; i < edges.size(); ++i) {
        auto [u, v] = edges[i];
        ++degree[u]; ++degree[v];
        sum += 2;
        printf("| %d-%d |", u, v);
        for (int x = 1; x <= n; ++x) printf(" %d |", degree[x]);
        printf(" %d | %d |\n", accumulate(degree.begin(), degree.end(), 0), (int)(2 * (i + 1)));
    }
    int isolated = 0, maxd = 0;
    for (int x = 1; x <= n; ++x) { isolated += degree[x] == 0; maxd = max(maxd, degree[x]); }
    printf("\nLargest degree %d (node 2: the edges 1-2 and 2-3 plus the loop counted twice). Isolated nodes: %d (node 5). Sum %d = 2 x 5.\n", maxd, isolated, sum);
}
