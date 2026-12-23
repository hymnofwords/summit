#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long R, D;
    scanf("%d %lld %lld", &n, &R, &D);
    vector<long long> s(n);
    for (auto& x : s) scanf("%lld", &x);
    sort(s.begin(), s.end());
    s.insert(s.begin(), 0);
    s.push_back(D);
    int m = s.size();
    const int INF = 1e9;
    vector<int> dp(m, INF);                    // dp[i] = fewest refuels to be standing at point i with a full tank
    dp[0] = 0;
    for (int i = 1; i < m; ++i)
        for (int j = 0; j < i; ++j)
            if (dp[j] < INF && s[i] - s[j] <= R) dp[i] = min(dp[i], dp[j] + (i == m - 1 ? 0 : 1));
    printf("%d\n", dp[m - 1] >= INF ? -1 : dp[m - 1]);
}
