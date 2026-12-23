#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Values 3 1 2 1: counts of each value in prefixes, and the range from position 2 to 4.\n\n| prefix | count of 1 | count of 2 | count of 3 |\n|:---:|:---:|:---:|:---:|\n");
    int a[4] = {3, 1, 2, 1}, c[4] = {0};
    for (int i = 0; i <= 4; ++i) { if (i) ++c[a[i - 1]]; printf("| first %d | %d | %d | %d |\n", i, c[1], c[2], c[3]); }
    printf("\nRange 2..4 is prefix 4 minus prefix 1: two 1s, one 2, no 3.\n");
}
