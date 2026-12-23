#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int find(vector<int>& p, int x) { return p[x] == x ? x : p[x] = find(p, p[x]); }
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<array<int, 3>> e(m);
    for (auto& x : e) cin >> x[1] >> x[2] >> x[0];
    sort(e.begin(), e.end());
    int need = 0;
    for (int i = 0, t; i < k; ++i) cin >> t, need |= 1 << t;
    ll best = -1;
    for (int set = 0; set < (1 << n); ++set) {          // vertices of the tree: a minimum spanning tree on them
        if ((set & need) != need) continue;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        int parts = __builtin_popcount(set);
        ll cost = 0;
        for (auto [w, a, b] : e)
            if (set >> a & 1 && set >> b & 1 && find(p, a) != find(p, b)) p[find(p, a)] = find(p, b), cost += w, --parts;
        if (parts == 1 && (best < 0 || cost < best)) best = cost;
    }
    cout << best << "\n";
}
