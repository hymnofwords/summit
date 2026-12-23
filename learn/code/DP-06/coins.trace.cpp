#include <bits/stdc++.h>
using namespace std;
int main() {
    double p[3] = {0.3, 0.6, 0.8}, d[4] = {1, 0, 0, 0};
    printf("Three coins with head chances 0.3, 0.6, 0.8.\n\n| coins used | 0 heads | 1 head | 2 heads | 3 heads |\n|:---:|:---:|:---:|:---:|:---:|\n| 0 | 1 | 0 | 0 | 0 |\n");
    for (int i = 0; i < 3; ++i) {
        for (int h = i + 1; h >= 0; --h) d[h] = d[h] * (1 - p[i]) + (h ? d[h - 1] * p[i] : 0);
        printf("| %d | %.3f | %.3f | %.3f | %.3f |\n", i + 1, d[0], d[1], d[2], d[3]);
    }
    printf("\nAt least two heads: %.3f.\n", d[2] + d[3]);
}
