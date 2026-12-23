#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, n;
    scanf("%d %d", &L, &n);
    vector<int> l(n), r(n);
    set<long long> pts;                                      // doubled coordinates: 2c is the point c, 2c + 1 is just after it
    pts.insert(0); pts.insert(2LL * L);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &l[i], &r[i]);
        for (int c : {l[i], r[i]}) { pts.insert(2LL * c); pts.insert(2LL * c + 1); pts.insert(2LL * c - 1); }
    }
    vector<long long> need;
    for (long long x : pts) if (x >= 0 && x <= 2LL * L) need.push_back(x);
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (long long x : need) {
            bool in = false;
            for (int i = 0; i < n; ++i) if ((mask >> i & 1) && 2LL * l[i] <= x && x <= 2LL * r[i]) in = true;
            if (!in) { ok = false; break; }
        }
        if (ok) best = min(best, __builtin_popcount(mask));
    }
    printf("%d\n", best == INT_MAX ? -1 : best);
}
