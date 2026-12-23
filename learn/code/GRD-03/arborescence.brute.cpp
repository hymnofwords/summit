#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    ll best = -1;
    for (int mask = 0; mask < (1 << m); ++mask) {
        if (__builtin_popcount(mask) != n - 1) continue;
        vector<int> reach(n, 0);
        reach[0] = 1;
        ll cost = 0;
        for (int r = 0; r < n; ++r)
            for (int i = 0; i < m; ++i)
                if (mask >> i & 1 && reach[e[i][0]]) reach[e[i][1]] = 1;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) cost += e[i][2];
        if (count(reach.begin(), reach.end(), 1) == n && (best < 0 || cost < best)) best = cost;
    }
    cout << best << "\n";
}
