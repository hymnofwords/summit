#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, q, t;
    scanf("%d %d %d %d", &n, &m, &q, &t);
    vector<vector<int>> cnt(n + 1, vector<int>(m + 1, 0));
    while (q--) {
        int r1, c1, r2, c2;
        scanf("%d %d %d %d", &r1, &c1, &r2, &c2);
        for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) ++cnt[i][j];     // paint every cell of the sheet
    }
    int count = 0;
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) count += cnt[i][j] >= t;
    printf("%d\n", count);
}
