#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    build();
    printf("LCA of 8 and 5. First lift the deeper node, then try jumps from big to small.\n\n| phase | j | a | b | decision |\n|:---|:---:|:---:|:---:|:---|\n");
    int a = 8, b = 5;
    printf("| start | | %d | %d | depths 4 and 2 |\n", a, b);
    for (int j = 2; j >= 0; --j) if (dep[a] - (1 << j) >= dep[b]) { a = up[j][a]; printf("| level | %d | %d | %d | lift a by %d |\n", j, a, b, 1 << j); }
    for (int j = 2; j >= 0; --j) { int x = up[j][a], y = up[j][b]; if (x != y) { a = x, b = y; printf("| together | %d | %d | %d | targets differ: jump |\n", j, a, b); } else printf("| together | %d | %d | %d | targets equal (%d): skip |\n", j, a, b, x); }
    printf("\nThe answer is the parent of a: %d.\n", up[0][a]);
}
