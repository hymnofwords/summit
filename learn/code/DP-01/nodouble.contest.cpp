// Ordered sums with no repeated neighbour, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    const long long MOD = 1000000007;
    // [region snippet]
    vector<vector<long long>> ends(n + 1, vector<long long>(k + 1, 0));
    vector<long long> total(n + 1, 0);
    total[0] = 1;
    for (int s = 1; s <= n; ++s)
        for (int p = 1; p <= k && p <= s; ++p) {
            ends[s][p] = (total[s - p] - ends[s - p][p] + MOD) % MOD;
            total[s] = (total[s] + ends[s][p]) % MOD;
        }
    // [endregion]
    printf("%lld\n", total[n]);
}
