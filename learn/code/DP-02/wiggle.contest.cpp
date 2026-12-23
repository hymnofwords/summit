// Gentle array, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, d;
    scanf("%d %d %d", &n, &m, &d);
    const long long MOD = 998244353;
    // [region snippet]
    vector<long long> ways(m + 1, 0), next(m + 1);
    for (int i = 0; i < n; ++i) {
        int a;
        scanf("%d", &a);
        fill(next.begin(), next.end(), 0);
        for (int v = 1; v <= m; ++v) {
            if (a && a != v) continue;
            if (i == 0) next[v] = 1;
            else
                for (int u = max(1, v - d); u <= min(m, v + d); ++u) next[v] = (next[v] + ways[u]) % MOD;
        }
        ways = next;
    }
    long long total = 0;
    for (int v = 1; v <= m; ++v) total = (total + ways[v]) % MOD;
    // [endregion]
    printf("%lld\n", total);
}
