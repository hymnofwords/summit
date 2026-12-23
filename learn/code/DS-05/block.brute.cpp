#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<vector<long long>> a(n, vector<long long>(m));
    for (auto& row : a) for (auto& x : row) scanf("%lld", &x);
    long long best = LLONG_MIN;
    for (int i = 0; i + k <= n; ++i)
        for (int j = 0; j + k <= m; ++j) {
            long long s = 0;
            for (int x = i; x < i + k; ++x)
                for (int y = j; y < j + k; ++y) s += a[x][y];      // add up the block cell by cell
            best = max(best, s);
        }
    printf("%lld\n", best);
}
