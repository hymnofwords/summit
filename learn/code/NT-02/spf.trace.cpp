#include <bits/stdc++.h>
using namespace std;
// The smallest-prime-factor table for 2..30, then two numbers factorised by peeling off spf.
int main() {
    int n = 30;
    vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i)
        if (!spf[i]) for (int m = i; m <= n; m += i) if (!spf[m]) spf[m] = i;
    printf("| x |");
    for (int x = 2; x <= n; ++x) printf(" %d |", x);
    printf("\n|---|");
    for (int x = 2; x <= n; ++x) printf("---:|");
    printf("\n| spf[x] |");
    for (int x = 2; x <= n; ++x) printf(" %d |", spf[x]);
    printf("\n\n");
    for (int x : {28, 30}) {
        printf("Factorising %d:", x);
        int y = x;
        while (y > 1) { printf(" %d -> divide by spf = %d ->", y, spf[y]); y /= spf[y]; }
        printf(" 1\n\n");
    }
    printf("Now the bigger table is needed for 360 (needs spf up to 360, shown as steps only):");
    vector<int> big(361, 0);
    for (int i = 2; i <= 360; ++i) if (!big[i]) for (int m = i; m <= 360; m += i) if (!big[m]) big[m] = i;
    int y = 360;
    while (y > 1) { printf(" %d", big[y]); y /= big[y]; }
    printf(" (so 360 = 2^3 * 3^2 * 5)\n");
}
