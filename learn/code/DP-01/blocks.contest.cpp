// Splitting a row into blocks, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) { long long x; scanf("%lld", &x); prefix[i + 1] = prefix[i] + x; }
    // [region snippet]
    const long long INF = 1LL << 62;
    vector<vector<long long>> cost(k + 1, vector<long long>(n + 1, INF));
    cost[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = j; i <= n; ++i)
            for (int cut = j - 1; cut < i; ++cut)
                if (cost[j - 1][cut] < INF) {
                    long long sum = prefix[i] - prefix[cut];
                    cost[j][i] = min(cost[j][i], cost[j - 1][cut] + sum * sum);
                }
    // [endregion]
    printf("%lld\n", cost[k][n]);
}
