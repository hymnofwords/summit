#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Merging the sorted halves 2 4 5 and 1 3 6, counting inversions across them.\n\n| step | taken | from | left elements still waiting | inversions added | total |\n|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    int L[3] = {2, 4, 5}, R[3] = {1, 3, 6}, i = 0, j = 0, total = 0;
    for (int s = 1; s <= 6; ++s) {
        bool left = j == 3 || (i < 3 && L[i] <= R[j]);
        int add = left ? 0 : 3 - i, v = left ? L[i++] : R[j++];
        total += add;
        printf("| %d | %d | %s | %d | %d | %d |\n", s, v, left ? "left" : "right", 3 - i, add, total);
    }
    printf("\n%d pairs cross the middle: (2,1), (4,1), (5,1), (4,3), (5,3).\n", total);
}
