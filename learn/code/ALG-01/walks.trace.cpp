#include <bits/stdc++.h>
using namespace std;
int main() {
    int t[3][3] = {{0, 1, 1}, {0, 0, 1}, {1, 0, 0}}, cur[3] = {1, 0, 0};
    printf("Edges 1-2, 1-3, 2-3, 3-1. Walks that start at node 1.\n\n| steps | to node 1 | to node 2 | to node 3 |\n|:---:|:---:|:---:|:---:|\n| 0 | 1 | 0 | 0 |\n");
    for (int s = 1; s <= 4; ++s) {
        int nx[3] = {0, 0, 0};
        for (int u = 0; u < 3; ++u) for (int v = 0; v < 3; ++v) nx[v] += cur[u] * t[u][v];
        copy(nx, nx + 3, cur);
        printf("| %d | %d | %d | %d |\n", s, cur[0], cur[1], cur[2]);
    }
}
