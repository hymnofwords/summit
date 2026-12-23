#include <bits/stdc++.h>
using namespace std;
// Why the middle: the worst case of a search that splits the candidates unevenly. The judge always answers so that the
// larger part is left, which is what an adaptive judge may do.
int worstCase(long long n, double fraction) {
    int asked = 0;
    while (n > 1) {
        long long small = max(1LL, (long long)(n * fraction));
        n = max(small, n - small);
        ++asked;
    }
    return asked;
}
int main() {
    printf("| split rule (the question cuts off this part of the candidates) | n = 1000 | n = 1000000 | n = 10^9 |\n|---|---:|---:|---:|\n");
    for (double f : {0.5, 0.45, 0.4, 0.25, 0.1, 0.01}) {
        char label[64];
        snprintf(label, sizeof label, "%.0f%% cut off, %.0f%% left", f * 100, (1 - f) * 100);
        printf("| %s | %d | %d | %d |\n", label, worstCase(1000, f), worstCase(1000000, f), worstCase(1000000000, f));
    }
    printf("| one place at a time (a linear scan) | 999 | 999999 | 999999999 |\n");
    printf("\nThe even split is the best a yes-or-no question can do. A split that is only a little uneven already costs several extra questions, and a very uneven one is no better than scanning.\n");
}
