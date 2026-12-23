// At most k roads, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<array<int, 3>> e(m);
    for (auto& x : e) scanf("%d %d %d", &x[0], &x[1], &x[2]);
    // [region snippet]
    const long long INF = LLONG_MAX / 4;
    vector<long long> d(n + 1, INF);
    d[1] = 0;
    for (int r = 0; r < k; ++r) {
        vector<long long> nd = d;
        for (auto [a, b, c] : e)
            if (d[a] < INF) nd[b] = min(nd[b], d[a] + c);
        if (nd == d) break;
        d = nd;
    }
    // [endregion]
    printf("%lld\n", d[n] >= INF ? -1 : d[n]);
}
