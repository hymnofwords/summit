#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v;
    int best = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        vector<int> out(n, 0), in(n, 0);
        bool ok = true;
        for (int i = 0; i < m && ok; ++i)
            if (mask >> i & 1) ok = !out[e[i].first]++ && !in[e[i].second]++;
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    cout << n - best << "\n";
}
