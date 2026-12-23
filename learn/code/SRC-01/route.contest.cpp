#include <bits/stdc++.h>
using namespace std;
int n, d[9][9], m, ra[100], rb[100], pos[9], ord[9];
long long best = -1;
bool used[9];
void go(int p, long long len) {
    if (p == n) {
        for (int i = 0; i < m; ++i) if (pos[ra[i]] > pos[rb[i]]) return;
        if (best < 0 || len < best) best = len;
        return;
    }
    for (int s = 1; s < n; ++s) if (!used[s]) {
        used[s] = true; pos[s] = p; ord[p] = s;
        go(p + 1, len + d[ord[p - 1]][s]);
        used[s] = false;
    }
}
int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) scanf("%d", &d[i][j]);
    scanf("%d", &m);
    for (int i = 0; i < m; ++i) { scanf("%d %d", &ra[i], &rb[i]); --ra[i]; --rb[i]; }
    used[0] = true; pos[0] = 0; ord[0] = 0;
    go(1, 0);
    printf("%lld\n", best);
}
