#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    while (k--) {
        int l, r;
        cin >> l >> r;
        vector<int> lab(n);
        iota(lab.begin(), lab.end(), 0);
        for (int i = l - 1; i < r; ++i) {
            int x = lab[e[i].first], y = lab[e[i].second];
            for (int& v : lab) if (v == x) v = y;
        }
        cout << set<int>(lab.begin(), lab.end()).size() << "\n";
    }
}
