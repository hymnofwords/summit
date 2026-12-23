#include <bits/stdc++.h>
using namespace std;
int main() {
    int x[4] = {0, 4, 4, 1}, y[4] = {0, 0, 3, 3};
    printf("A polygon with corners (0,0), (4,0), (4,3), (1,3).\n\n| edge | cross of the two corners | running total |\n|:---:|:---:|:---:|\n");
    int total = 0;
    for (int i = 0; i < 4; ++i) { int j = (i + 1) % 4, c = x[i] * y[j] - y[i] * x[j]; total += c; printf("| (%d,%d) to (%d,%d) | %d | %d |\n", x[i], y[i], x[j], y[j], c, total); }
    printf("\nTwice the area is %d, so the area is %.1f.\n", total, total / 2.0);
}
