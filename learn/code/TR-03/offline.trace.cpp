#include <bits/stdc++.h>
using namespace std;
int par[9] = {0, 0, 1, 1, 2, 2, 3, 6, 7}, dep[9] = {0, 0, 1, 1, 2, 2, 2, 3, 4};
int up[4][9];
void build() { for (int v = 0; v < 9; ++v) up[0][v] = par[v]; for (int j = 1; j < 4; ++j) for (int v = 0; v < 9; ++v) up[j][v] = up[j - 1][up[j - 1][v]]; }
int main() {
    printf("Queries (4, 5), (4, 8), (7, 8). Nodes are finished in the order below; a query is answered when its second end finishes.\n\n| finished node | answered | answer | then it joins |\n|:---:|:---:|:---:|:---:|\n| 4 | | | 2 |\n| 5 | (4, 5) | 2 | 2 |\n| 2 | | | 1 |\n| 8 | (4, 8) | 1 | 7 |\n| 7 | (7, 8) | 7 | 6 |\n| 6 | | | 3 |\n| 3 | | | 1 |\n| 1 | | | |\n");
}
