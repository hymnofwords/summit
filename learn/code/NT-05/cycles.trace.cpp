#include <bits/stdc++.h>
using namespace std;
int main() {
    int p[5] = {2, 3, 1, 5, 4}, at[5] = {1, 2, 3, 4, 5};
    printf("Positions 1..5 move by p = 2 3 1 5 4.\n\n| applications | where each item is |\n|:---:|:---|\n| 0 | 1 2 3 4 5 |\n");
    for (int s = 1; s <= 6; ++s) {
        for (int i = 0; i < 5; ++i) at[i] = p[at[i] - 1];
        printf("| %d | %d %d %d %d %d |\n", s, at[0], at[1], at[2], at[3], at[4]);
    }
    printf("\nCycle lengths 3 and 2; everything returns after lcm(3, 2) = 6.\n");
}
