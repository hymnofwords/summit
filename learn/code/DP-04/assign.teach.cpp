#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long assignJobs(const vector<vector<long long>>& c) {
    int n = c.size();
    vector<long long> dp(1 << n, LLONG_MAX);       // dp[mask]: cheapest way to give out exactly these jobs
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int worker = __builtin_popcount(mask);     // the next worker without a job
        if (worker == n) continue;
        for (int job = 0; job < n; ++job)
            if (!(mask >> job & 1)) {
                int bigger = mask | 1 << job;
                dp[bigger] = min(dp[bigger], dp[mask] + c[worker][job]);
            }
    }
    return dp.back();
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    cout << assignJobs(c) << "\n";
}
