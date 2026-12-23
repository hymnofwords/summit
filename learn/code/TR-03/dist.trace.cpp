#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    int w[9] = {0, 0, 4, 1, 2, 7, 3, 5, 6}; long long d[9] = {};
    for (int v = 2; v <= 8; ++v) d[v] = d[par[v]] + w[v];
    printf("Edge weights: each node shows the weight of the edge to its parent.\n\n| v | parent | edge weight | depth | weighted depth |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int v = 1; v <= 8; ++v) printf("| %d | %d | %d | %d | %lld |\n", v, par[v], w[v], dep[v], d[v]);
    printf("\nFor 8 and 5 the LCA is 1. Edges: 4 + 2 - 0 = 6. Weight: %lld + %lld - 0 = %lld.\n", d[8], d[5], d[8] + d[5]);
}
