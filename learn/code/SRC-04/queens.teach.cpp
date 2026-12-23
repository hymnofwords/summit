// queens: an n x n board, n lines of '.' (empty) and 'Q' (a queen already standing there).
// Count the ways to add queens until there are n, no two attacking each other. The queens already there stay.
#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> need;                       // need[y] = column of the queen already in row y, or -1
vector<char> column, diag1, diag2;
long long answer = 0;
void place(int y) {
    if (y == n) { ++answer; return; }
    for (int x = 0; x < n; ++x) {
        if (need[y] >= 0 && need[y] != x) continue;                  // this row's queen is fixed
        if (column[x] || diag1[x + y] || diag2[x - y + n - 1]) continue;
        column[x] = diag1[x + y] = diag2[x - y + n - 1] = 1;
        place(y + 1);
        column[x] = diag1[x + y] = diag2[x - y + n - 1] = 0;
    }
}
int main() {
    scanf("%d", &n);
    need.assign(n, -1);
    vector<int> inColumn(n, 0);
    bool bad = false;
    char buf[64];
    for (int y = 0; y < n; ++y) {
        scanf("%s", buf);
        for (int x = 0; x < n; ++x)
            if (buf[x] == 'Q') {
                if (need[y] >= 0) bad = true;                         // two queens in one row
                need[y] = x;
                if (++inColumn[x] > 1) bad = true;                    // two in one column
            }
    }
    column.assign(n, 0);
    diag1.assign(2 * n, 0);
    diag2.assign(2 * n, 0);
    if (!bad) place(0);
    printf("%lld\n", answer);
}
