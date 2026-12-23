// Schedule gaps, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> e(m);
    for (auto& r : e) scanf("%d %d %d", &r[0], &r[1], &r[2]);
    // [region snippet]
    vector<long long> x(n + 1, 0);
    bool ok = false;
    for (int round = 1; round <= n && !ok; ++round) {
        bool changed = false;
        for (auto [a, b, c] : e)
            if (x[a] + c < x[b]) x[b] = x[a] + c, changed = true;
        ok = !changed;
    }
    // [endregion]
    if (!ok) { puts("NO"); return 0; }
    long long s = 0;
    for (int i = 1; i <= n; ++i) s += x[i];
    printf("%lld\n", s);
}
