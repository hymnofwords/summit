#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<tuple<int, int, int>> es(m);
    for (auto& [u, v, c] : es) cin >> u >> v >> c;
    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (!(mask >> s & 1) || (mask >> t & 1)) continue;
        ll cut = 0;
        for (auto [u, v, c] : es)
            if ((mask >> u & 1) && !(mask >> v & 1)) cut += c;
        best = min(best, cut);
    }
    cout << best << "\n";
}
