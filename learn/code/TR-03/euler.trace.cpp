#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    vector<int> t = {1, 2, 4, 2, 5, 2, 1, 3, 6, 7, 8, 7, 6, 3, 1};
    printf("The walk writes a node each time it arrives or returns.\n\n| position | node | depth |\n|:---:|:---:|:---:|\n");
    for (size_t i = 0; i < t.size(); ++i) printf("| %zu | %d | %d |\n", i, t[i], dep[t[i]]);
    printf("\nNode 5 first appears at position 4 and node 8 at position 10. The smallest depth between them is at position 6, node 1.\n");
}
