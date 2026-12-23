// Brute force: try every set of n-1 roads, keep the trees, take the largest and smallest totals.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    long long lo = LLONG_MAX, hi = LLONG_MIN;
    for (int mask = 0; mask < (1 << m); ++mask) {
        if (__builtin_popcount(mask) != n - 1) continue;
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
        bool tree = true;
        long long t = 0;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) {
                int x = find(e[i][0]), y = find(e[i][1]);
                if (x == y) tree = false;
                p[x] = y;
                t += e[i][2];
            }
        if (tree) lo = min(lo, t), hi = max(hi, t);
    }
    cout << hi - lo << "\n";
}
