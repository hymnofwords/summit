#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<vector<int>> r(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i) r[i][i] = 1;
    for (int i = 0; i < m; ++i) { int a, b; scanf("%d %d", &a, &b); r[a][b] = r[b][a] = 1; }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) if (r[i][k] && r[k][j]) r[i][j] = 1;
    int big = 0, alone = 0;
    for (int i = 1; i <= n; ++i) { int s = 0; for (int j = 1; j <= n; ++j) s += r[i][j]; big = max(big, s); alone += s == 1; }
    printf("%d %d\n", big, alone);
}
