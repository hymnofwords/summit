#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long shortestTour(const vector<vector<long long>>& d) {
    int n = d.size();
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> dp(1 << n, vector<long long>(n, INF));
    dp[1][0] = 0;                                  // at city 0, having visited only city 0
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int last = 0; last < n; ++last) {
            if (dp[mask][last] == INF) continue;
            for (int to = 0; to < n; ++to)
                if (!(mask >> to & 1)) {
                    long long& cell = dp[mask | 1 << to][to];
                    cell = min(cell, dp[mask][last] + d[last][to]);
                }
        }
    long long best = n == 1 ? 0 : INF;
    for (int last = 1; last < n; ++last) best = min(best, dp.back()[last] + d[last][0]);
    return best;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    cout << shortestTour(c) << "\n";
}
