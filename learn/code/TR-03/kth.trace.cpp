#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    build();
    printf("The 3rd ancestor of node 8 (3 = 2 + 1).\n\n| bit j | is it set in 3? | jump | node afterwards |\n|:---:|:---:|:---:|:---:|\n");
    int v = 8, k = 3;
    for (int j = 0; j < 3; ++j) { bool on = k >> j & 1; int before = v; if (on) v = up[j][v]; printf("| %d | %s | %s | %d |\n", j, on ? "yes" : "no", on ? (to_string(before) + " up " + to_string(1 << j)).c_str() : "stay", v); }
    printf("\nThe 3rd ancestor of 8 is %d.\n", v);
}
