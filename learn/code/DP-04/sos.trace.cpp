#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    printf("a has one value per 3-bit mask. Each column adds the version of the mask with one bit removed.\n\n| mask | start | after bit 0 | after bit 1 | after bit 2 |\n|:---:|:---:|:---:|:---:|:---:|\n");
    long long col[4][8];
    for (int m = 0; m < 8; ++m) col[0][m] = a[m];
    for (int b = 0; b < 3; ++b) for (int m = 0; m < 8; ++m) col[b + 1][m] = col[b][m] + ((m >> b & 1) ? col[b][m ^ 1 << b] : 0);
    for (int m = 0; m < 8; ++m) printf("| %d%d%d | %lld | %lld | %lld | %lld |\n", m >> 2 & 1, m >> 1 & 1, m & 1, col[0][m], col[1][m], col[2][m], col[3][m]);
    printf("\nThe last entry is the sum of all eight values, %lld.\n", col[3][7]);
}
