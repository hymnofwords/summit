#include <bits/stdc++.h>
using namespace std;
// A 3 x 5 board cut into 2 x 2 blocks. One king in the top-left square of every block.
int main() {
    int r = 3, c = 5;
    printf("board %d rows x %d columns. Blocks: %d rows of blocks x %d columns of blocks = %d blocks.\n\n", r, c, (r + 1) / 2, (c + 1) / 2, ((r + 1) / 2) * ((c + 1) / 2));
    printf("| row |");
    for (int j = 1; j <= c; ++j) printf(" col %d |", j);
    printf("\n|---:|");
    for (int j = 1; j <= c; ++j) printf("---|");
    printf("\n");
    int kings = 0;
    for (int i = 0; i < r; ++i) {
        printf("| %d |", i + 1);
        for (int j = 0; j < c; ++j) {
            bool king = i % 2 == 0 && j % 2 == 0;
            kings += king;
            printf(" %s |", king ? "K" : ".");
        }
        printf("\n");
    }
    printf("\nKings placed: %d. Blocks: %d. A block cannot hold two kings (any two of its squares touch), so %d is the most.\n", kings, ((r + 1) / 2) * ((c + 1) / 2), kings);
}
