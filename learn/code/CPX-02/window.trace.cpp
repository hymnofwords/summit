#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Longest block with sum at most 7 in 2 1 3 4 1 1.\n\n| r | a[r] | l after shrinking | sum | length | best | pointer moves so far |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    int a[6] = {2, 1, 3, 4, 1, 1}, l = 0, sum = 0, best = 0, moves = 0;
    for (int r = 0; r < 6; ++r) {
        sum += a[r]; ++moves;
        while (sum > 7) sum -= a[l++], ++moves;
        best = max(best, r - l + 1);
        printf("| %d | %d | %d | %d | %d | %d | %d |\n", r, a[r], l, sum, r - l + 1, best, moves);
    }
    printf("\n%d pointer moves, never more than 2 x 6 = 12.\n", moves);
}
