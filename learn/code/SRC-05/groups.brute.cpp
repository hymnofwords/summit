#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<long long> h(n);
    for (auto& v : h) scanf("%lld", &v);
    const long long INF = LLONG_MAX;
    // f[g][i]: the smallest largest spread when the first i people form exactly g groups
    vector<vector<long long>> f(k + 1, vector<long long>(n + 1, INF));
    f[0][0] = 0;
    for (int g = 1; g <= k; ++g)
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < i; ++j) {            // the last group is people j .. i-1
                if (f[g - 1][j] == INF) continue;
                long long lo = *min_element(h.begin() + j, h.begin() + i), hi = *max_element(h.begin() + j, h.begin() + i);
                f[g][i] = min(f[g][i], max(f[g - 1][j], hi - lo));
            }
    long long best = INF;
    for (int g = 1; g <= k; ++g) best = min(best, f[g][n]);
    printf("%lld\n", best);
}
