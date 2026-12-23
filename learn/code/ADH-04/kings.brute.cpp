#include <bits/stdc++.h>
using namespace std;
int main() {
    int r, c;
    scanf("%d %d", &r, &c);
    int best = 0;
    for (int mask = 0; mask < (1 << (r * c)); ++mask) {      // every placement of kings on the board
        bool ok = true;
        for (int a = 0; a < r * c && ok; ++a) {
            if (!(mask >> a & 1)) continue;
            for (int b = a + 1; b < r * c && ok; ++b) {
                if (!(mask >> b & 1)) continue;
                if (abs(a / c - b / c) <= 1 && abs(a % c - b % c) <= 1) ok = false;
            }
        }
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    printf("%d\n", best);
}
