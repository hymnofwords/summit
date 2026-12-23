#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    for (int skip = 0; skip < m; ++skip) {
        vector<int> lab(n);
        iota(lab.begin(), lab.end(), 0);
        for (int i = 0; i < m; ++i)
            if (i != skip) {
                int a = lab[e[i].first], b = lab[e[i].second];
                for (int& v : lab) if (v == a) v = b;
            }
        cout << set<int>(lab.begin(), lab.end()).size() << " ";
    }
    cout << "\n";
}
