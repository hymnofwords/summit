#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int a, b, m;
    cin >> a >> b >> m;
    vector<pair<int, int>> es(m);
    for (auto& [u, v] : es) cin >> u >> v;
    int best = 0;
    for (int mask = 0; mask < (1 << (a + b)); ++mask) {
        bool ok = true;
        for (auto [u, v] : es) ok &= !((mask >> u & 1) && (mask >> (a + v) & 1));
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    cout << best << "\n";
}
