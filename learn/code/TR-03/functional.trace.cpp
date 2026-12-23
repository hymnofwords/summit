#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    int f[7] = {0, 2, 3, 4, 5, 3, 1}, u[3][7];
    for (int x = 1; x <= 6; ++x) u[0][x] = f[x];
    for (int j = 1; j < 3; ++j) for (int x = 1; x <= 6; ++x) u[j][x] = u[j - 1][u[j - 1][x]];
    printf("Arrows 1->2, 2->3, 3->4, 4->5, 5->3, 6->1. Columns show where each start is after 1, 2 and 4 steps.\n\n| x | after 1 | after 2 | after 4 |\n|:---:|:---:|:---:|:---:|\n");
    for (int x = 1; x <= 6; ++x) printf("| %d | %d | %d | %d |\n", x, u[0][x], u[1][x], u[2][x]);
    printf("\nSeven steps from 6 use 4 + 2 + 1: 6 to %d, to %d, to %d.\n", u[2][6], u[1][u[2][6]], u[0][u[1][u[2][6]]]);
}
