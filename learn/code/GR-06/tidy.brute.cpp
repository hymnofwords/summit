#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    do {
        bool ok = true;
        for (auto [a, b] : e) ok &= p[a] < p[b];
        if (ok) break;
    } while (next_permutation(p.begin(), p.end()));
    for (int x : p) cout << x << " ";
    int kept = 0;
    for (int skip = 0; skip < m; ++skip) {            // is there a detour without this arrow?
        vector<char> seen(n, 0);
        seen[e[skip].first] = 1;
        for (int round = 0; round < n; ++round)
            for (int i = 0; i < m; ++i) if (i != skip && seen[e[i].first]) seen[e[i].second] = 1;
        kept += !seen[e[skip].second];
    }
    cout << "\n" << kept << "\n";
}
