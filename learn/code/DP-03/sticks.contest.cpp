// Sticks, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int L, k;
    scanf("%d %d", &L, &k);
    vector<int> p(k + 2);
    p[0] = 0;
    for (int i = 1; i <= k; ++i) scanf("%d", &p[i]);
    p[k + 1] = L;
    // [region snippet]
    int m = k + 2;
    vector<vector<long long>> f(m, vector<long long>(m, 0));
    for (int gap = 2; gap < m; ++gap)
        for (int i = 0; i + gap < m; ++i) {
            int j = i + gap;
            long long best = LLONG_MAX;
            for (int mid = i + 1; mid < j; ++mid) best = min(best, f[i][mid] + f[mid][j]);
            f[i][j] = best + p[j] - p[i];
        }
    // [endregion]
    printf("%lld\n", f[0][m - 1]);
}
