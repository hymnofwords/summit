#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("All 9 draws of two values from 1..3.\n\n| draws | distinct | maximum |\n|:---:|:---:|:---:|\n");
    int d = 0, x = 0;
    for (int a = 1; a <= 3; ++a) for (int b = 1; b <= 3; ++b) {
        int k = a == b ? 1 : 2; d += k; x += max(a, b);
        printf("| %d %d | %d | %d |\n", a, b, k, max(a, b));
    }
    printf("\nTotals: distinct %d, maximum %d, each divided by 9.\n", d, x);
}
