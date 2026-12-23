#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int l, r, m;
    cin >> l >> r >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v, --u, --v;
    int best = l + r;
    for (int mask = 0; mask < (1 << (l + r)); ++mask) {
        bool ok = true;
        for (auto [u, v] : edges) ok = ok && ((mask >> u & 1) || (mask >> (l + v) & 1));
        if (ok) best = min(best, __builtin_popcount(mask));
    }
    cout << best << " OK\n";
}
