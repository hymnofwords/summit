#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<vector<int>> r(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i) r[i][i] = 1;
    for (int i = 0; i < m; ++i) { int a, b; scanf("%d %d", &a, &b); r[a][b] = 1; }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) if (r[i][k] && r[k][j]) r[i][j] = 1;
    int cnt = 0, big = 0;
    for (int j = 1; j <= n; ++j) if (r[1][j]) { ++cnt; big = j; }
    printf("%d %d\n", cnt, big);
}
