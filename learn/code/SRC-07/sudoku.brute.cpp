#include <bits/stdc++.h>
using namespace std;
int g[81], found;
bool ok(int cell, int d) {
    int r = cell / 9, c = cell % 9;
    for (int i = 0; i < 9; ++i) {
        if (i != c && g[r * 9 + i] == d) return false;
        if (i != r && g[i * 9 + c] == d) return false;
    }
    int br = r / 3 * 3, bc = c / 3 * 3;
    for (int i = br; i < br + 3; ++i) for (int j = bc; j < bc + 3; ++j) if ((i != r || j != c) && g[i * 9 + j] == d) return false;
    return true;
}
void go(int cell) {                                     // plain row-major order, every digit tried
    if (found >= 2) return;
    if (cell == 81) { ++found; return; }
    if (g[cell]) { go(cell + 1); return; }
    for (int d = 1; d <= 9; ++d) if (ok(cell, d)) { g[cell] = d; go(cell + 1); g[cell] = 0; }
}
int main() {
    for (int r = 0; r < 9; ++r) { char line[16]; scanf("%s", line); for (int c = 0; c < 9; ++c) g[r * 9 + c] = line[c] == '.' ? 0 : line[c] - '0'; }
    for (int i = 0; i < 81; ++i) if (g[i] && !ok(i, g[i])) { printf("0\n"); return 0; }
    go(0);
    printf("%d\n", found);
}
