#include <bits/stdc++.h>
using namespace std;
int main() {
    int s[4][4] = {{0, 10, 9, 0}, {10, 0, 0, 9}, {9, 0, 0, 0}, {0, 9, 0, 0}};
    printf("Four players. Scores: 0-1 is 10, 0-2 is 9, 1-3 is 9, all others 0. Player 0 is the lowest free player, so it chooses first.\n\n| first pair | score | pair left | score | total |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int j = 1; j < 4; ++j) { int a = -1, b = -1; for (int k = 1; k < 4; ++k) if (k != j) { if (a < 0) a = k; else b = k; }
        printf("| 0 and %d | %d | %d and %d | %d | %d |\n", j, s[0][j], a, b, s[a][b], s[0][j] + s[a][b]); }
    printf("\nThe best total is 18, although the single best pair scores 10.\n");
}
