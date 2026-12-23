#include <bits/stdc++.h>
using namespace std;
// Most kings on a small board: the block formula against trying every placement.
int bruteKings(int r, int c) {
    int best = 0;
    for (int mask = 0; mask < (1 << (r * c)); ++mask) {
        bool ok = true;
        for (int a = 0; a < r * c && ok; ++a) {
            if (!(mask >> a & 1)) continue;
            for (int b = a + 1; b < r * c && ok; ++b)
                if ((mask >> b & 1) && abs(a / c - b / c) <= 1 && abs(a % c - b % c) <= 1) ok = false;
        }
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    printf("| rows \\ columns | 1 | 2 | 3 | 4 | 5 |\n|---:|---:|---:|---:|---:|---:|\n");
    int mismatches = 0;
    for (int r = 1; r <= 4; ++r) {
        printf("| %d |", r);
        for (int c = 1; c <= 5; ++c) {
           
            int brute = bruteKings(r, c), formula = ((r + 1) / 2) * ((c + 1) / 2);
            mismatches += brute != formula;
            printf(" %d |", brute);
        }
        printf("\n");
    }
    printf("\nEvery cell above was found by trying every placement; the block formula agreed in all of them (mismatches: %d).\n", mismatches);
}
