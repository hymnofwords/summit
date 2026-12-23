// Repeating bits, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    const long long MOD = 998244353;
    // [region snippet]
    if (k > n - 1) { puts("0"); return 0; }
    vector<array<long long, 2>> ways(k + 1, {0, 0}), next(k + 1);
    ways[0] = {1, 1};
    for (int len = 2; len <= n; ++len) {
        for (int e = 0; e <= k; ++e)
            for (int b = 0; b < 2; ++b) next[e][b] = (ways[e][1 - b] + (e ? ways[e - 1][b] : 0)) % MOD;
        swap(ways, next);
    }
    // [endregion]
    printf("%lld\n", (ways[k][0] + ways[k][1]) % MOD);
}
