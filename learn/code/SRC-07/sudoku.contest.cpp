// Sudoku with a solution counter, contest version.
#include <bits/stdc++.h>
using namespace std;

int g[81], rowU[9], colU[9], boxU[9], found;

// [region snippet]
void solve() {
    if (found >= 2) return;
    int cell = -1, freeMask = 0, bestCnt = 10;
    for (int i = 0; i < 81; ++i) {
        if (g[i]) continue;
        int f = ~(rowU[i / 9] | colU[i % 9] | boxU[i / 27 * 3 + i % 9 / 3]) & 0x3FE;
        int c = popcount((unsigned)f);
        if (c < bestCnt) { bestCnt = c; cell = i; freeMask = f; if (c <= 1) break; }   // 0 or 1 choices: take it at once
    }
    if (cell < 0) { ++found; return; }
    int r = cell / 9, c = cell % 9, b = r / 3 * 3 + c / 3;
    for (; freeMask; freeMask &= freeMask - 1) {
        int d = countr_zero((unsigned)freeMask), bit = 1 << d;
        g[cell] = d; rowU[r] |= bit; colU[c] |= bit; boxU[b] |= bit;
        solve();
        g[cell] = 0; rowU[r] ^= bit; colU[c] ^= bit; boxU[b] ^= bit;
    }
}
// [endregion]

int main() {
    bool legal = true;
    for (int r = 0; r < 9; ++r) {
        char line[16];
        scanf("%s", line);
        for (int c = 0; c < 9; ++c) {
            if (line[c] == '.') continue;
            int d = line[c] - '0', bit = 1 << d, b = r / 3 * 3 + c / 3;
            if ((rowU[r] | colU[c] | boxU[b]) & bit) legal = false;
            g[r * 9 + c] = d; rowU[r] |= bit; colU[c] |= bit; boxU[b] |= bit;
        }
    }
    if (legal) solve();
    printf("%d\n", found);
}
