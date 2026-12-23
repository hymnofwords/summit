#include <bits/stdc++.h>
using namespace std;
// Three items (weight, value): (3, 4), (4, 5), (5, 6); capacity 7. The row best[0..7] after each item, downwards and upwards.
int main() {
    int W[3] = {3, 4, 5}, V[3] = {4, 5, 6}, C = 7;
    for (int dir = 0; dir < 2; ++dir) {
        vector<int> best(C + 1, 0);
        printf("%s\n\n| after item | best[0] | best[1] | best[2] | best[3] | best[4] | best[5] | best[6] | best[7] |\n|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n",
               dir == 0 ? "Capacity runs downwards (each item used at most once):" : "Capacity runs upwards (the same item can be used again):");
        printf("| start |");
        for (int c = 0; c <= C; ++c) printf(" %d |", best[c]);
        printf("\n");
        for (int i = 0; i < 3; ++i) {
            if (dir == 0) for (int c = C; c >= W[i]; --c) best[c] = max(best[c], best[c - W[i]] + V[i]);
            else for (int c = W[i]; c <= C; ++c) best[c] = max(best[c], best[c - W[i]] + V[i]);
            printf("| item %d (weight %d, value %d) |", i + 1, W[i], V[i]);
            for (int c = 0; c <= C; ++c) printf(" %d |", best[c]);
            printf("\n");
        }
        printf("\nAnswer for capacity %d: %d.\n\n", C, best[C]);
    }
    printf("The two rows differ after item 1: going upwards fills best[6] with 8, because the weight-3 item was used twice. The right answer for one copy of each item is 9 (items 1 and 2).\n");
}
