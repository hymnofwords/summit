#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    // [region snippet]
    const long long INF = LLONG_MAX / 4;
    int m = n - 1;                                 // city 0 is the fixed start: keep only the other n-1 in the mask
    vector<long long> dp((size_t)(1 << m) * max(m, 1), INF);
    for (int i = 0; i < m; ++i) dp[(size_t)(1 << i) * m + i] = c[0][i + 1];
    for (int s = 1; s < (1 << m); ++s)
        for (int last = 0; last < m; ++last) {
            long long cur = dp[(size_t)s * m + last];
            if (cur == INF) continue;
            for (int to = 0; to < m; ++to)
                if (!(s >> to & 1)) {
                    long long& cell = dp[(size_t)(s | 1 << to) * m + to];
                    cell = min(cell, cur + c[last + 1][to + 1]);
                }
        }
    long long best = m ? INF : 0;
    for (int last = 0; last < m; ++last) best = min(best, dp[(size_t)((1 << m) - 1) * m + last] + c[last + 1][0]);
    // [endregion]
    cout << best << "\n";
}
