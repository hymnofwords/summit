#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("The recursion tree of T(n) = 2 T(n/2) + n for n = 16, and of T(n) = 3 T(n/2) + n.\n\n| level | problem size | calls (2 children) | work on level | calls (3 children) | work on level |\n|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    int size = 16, c2 = 1, c3 = 1, s2 = 0, s3 = 0;
    for (int level = 0; size >= 1; ++level, size /= 2, c2 *= 2, c3 *= 3) {
        printf("| %d | %d | %d | %d | %d | %d |\n", level, size, c2, c2 * size, c3, c3 * size);
        s2 += c2 * size, s3 += c3 * size;
    }
    printf("\nTotals: %d with two children (every level costs 16), %d with three (levels grow by 3/2).\n", s2, s3);
}
