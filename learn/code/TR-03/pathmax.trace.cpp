#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    build(); int w[9] = {0, 0, 4, 1, 2, 7, 3, 5, 6}, mx[3][9] = {};
    for (int v = 0; v < 9; ++v) mx[0][v] = w[v];
    for (int j = 1; j < 3; ++j) for (int v = 0; v < 9; ++v) mx[j][v] = max(mx[j - 1][v], mx[j - 1][up[j - 1][v]]);
    printf("Largest edge on each jump.\n\n| v | edge to parent | best of 2 steps | best of 4 steps |\n|:---:|:---:|:---:|:---:|\n");
    for (int v = 1; v <= 8; ++v) printf("| %d | %d | %d | %d |\n", v, mx[0][v], mx[1][v], mx[2][v]);
    printf("\nPath 8 to 5: the 4-step jump from 8 gives %d, the 2-step jump from 5 gives %d, so the largest edge is %d.\n", mx[2][8], mx[1][5], max(mx[2][8], mx[1][5]));
}
