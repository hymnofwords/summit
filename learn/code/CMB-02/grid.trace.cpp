#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A 3 by 4 grid with blocked cells (1,3) and (2,2). Each cell shows the number of right/down paths reaching it.\n\n| row | col 1 | col 2 | col 3 | col 4 |\n|:---:|:---:|:---:|:---:|:---:|\n");
    long long g[4][5] = {};
    for (int r = 1; r <= 3; ++r) {
        printf("| %d |", r);
        for (int c = 1; c <= 4; ++c) {
            bool bad = (r == 1 && c == 3) || (r == 2 && c == 2);
            g[r][c] = bad ? 0 : (r == 1 && c == 1) ? 1 : g[r - 1][c] + g[r][c - 1];
            if (bad) printf(" X |"); else printf(" %lld |", g[r][c]);
        }
        printf("\n");
    }
    printf("\nInclusion-exclusion by first blocked cell: all paths C(5,2) = 10. First blocked (1,3): 1 path to it, then 3 to the goal, 3 bad. First blocked (2,2): 2 paths to it, then 3 to the goal, 6 bad. 10 - 3 - 6 = %lld.\n", g[3][4]);
}
