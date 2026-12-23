#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int find(vector<int>& p, int x) { return p[x] == x ? x : p[x] = find(p, p[x]); }
int main() {
    int n, m, pairs;
    cin >> n >> m >> pairs;
    vector<array<int, 3>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    vector<pair<int, int>> need(pairs);
    for (auto& [a, b] : need) cin >> a >> b;
    ll best = -1;
    for (int set = 0; set < (1 << m); ++set) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        ll cost = 0;
        for (int i = 0; i < m; ++i)
            if (set >> i & 1) p[find(p, e[i][0])] = find(p, e[i][1]), cost += e[i][2];
        bool ok = true;
        for (auto [a, b] : need) ok &= find(p, a) == find(p, b);
        if (ok && (best < 0 || cost < best)) best = cost;
    }
    cout << best << "\n";
}
