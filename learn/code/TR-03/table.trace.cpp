#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    build();
    printf("Edges 1-2, 1-3, 2-4, 2-5, 3-6, 6-7, 7-8, rooted at 1. A 0 means the jump leaves the tree.\n\n| v | depth | 1 step | 2 steps | 4 steps |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int v = 1; v <= 8; ++v) printf("| %d | %d | %d | %d | %d |\n", v, dep[v], up[0][v], up[1][v], up[2][v]);
}
