#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<ll> cost(n);
    for (ll& c : cost) cin >> c;
    vector<int> near(n, 0);
    while (m--) {
        int a, b;
        cin >> a >> b;
        near[a] |= 1 << b, near[b] |= 1 << a;
    }
    int need = 0;
    for (int i = 0, t; i < k; ++i) cin >> t, need |= 1 << t;
    ll best = -1;
    for (int set = 1; set < (1 << n); ++set) {
        if ((set & need) != need) continue;
        int seen = set & -set, old = 0;
        while (seen != old) {
            old = seen;
            for (int v = 0; v < n; ++v)
                if (seen >> v & 1) seen |= near[v] & set;
        }
        if (seen != set) continue;
        ll sum = 0;
        for (int v = 0; v < n; ++v)
            if (set >> v & 1) sum += cost[v];
        if (best < 0 || sum < best) best = sum;
    }
    cout << best << "\n";
}
