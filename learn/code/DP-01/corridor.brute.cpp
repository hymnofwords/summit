#include <bits/stdc++.h>
using namespace std;
int n;
bool used[2][16];
long long count() {
    // find the first empty cell going column by column; every tiling must cover it with exactly one tile
    for (int c = 0; c < n; ++c)
        for (int r = 0; r < 2; ++r) {
            if (used[r][c]) continue;
            long long total = 0;
            if (!used[1 - r][c]) {                          // vertical domino
                used[r][c] = used[1 - r][c] = true; total += count(); used[r][c] = used[1 - r][c] = false;
            }
            if (c + 1 < n && !used[r][c + 1]) {             // horizontal domino
                used[r][c] = used[r][c + 1] = true; total += count(); used[r][c] = used[r][c + 1] = false;
            }
            if (r == 0 && c + 1 < n && !used[1][c] && !used[0][c + 1] && !used[1][c + 1]) {   // square
                used[0][c] = used[1][c] = used[0][c + 1] = used[1][c + 1] = true; total += count();
                used[0][c] = used[1][c] = used[0][c + 1] = used[1][c + 1] = false;
            }
            return total;
        }
    return 1;
}
int main() {
    scanf("%d", &n);
    printf("%lld\n", count() % 1000000007);
}
