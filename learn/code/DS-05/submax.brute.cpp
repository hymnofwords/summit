#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<long long>> a(n, vector<long long>(m));
    for (auto& row : a) for (auto& x : row) scanf("%lld", &x);
    long long best = LLONG_MIN;
    for (int r1 = 0; r1 < n; ++r1) for (int r2 = r1; r2 < n; ++r2)
        for (int c1 = 0; c1 < m; ++c1) for (int c2 = c1; c2 < m; ++c2) {
            long long s = 0;
            for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) s += a[i][j];
            best = max(best, s);
        }
    printf("%lld\n", best);
}
