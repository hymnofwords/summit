// Peaceful groups, contest version: the group of the lowest person is that person plus a submask of the rest.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> quarrel(n, 0);
    while (m--) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u; --v;
        quarrel[u] |= 1 << v;
        quarrel[v] |= 1 << u;
    }
    // [region snippet]
    int full = (1 << n) - 1;
    vector<char> ok(1 << n, 1);
    for (int s = 1; s <= full; ++s) {
        int who = __builtin_ctz(s), rest = s & (s - 1);
        ok[s] = ok[rest] && !(quarrel[who] & rest);
    }
    vector<ll> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 1; mask <= full; ++mask) {
        int low = mask & -mask, others = mask ^ low;
        // the group of the lowest person is low | sub for every submask sub of the others (sub = 0 included)
        for (int sub = others;; sub = (sub - 1) & others) {
            if (ok[low | sub]) dp[mask] += dp[others ^ sub];
            if (sub == 0) break;
        }
    }
    // [endregion]
    printf("%lld\n", dp[full]);
}
