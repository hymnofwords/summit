#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    vector<char> gone(m, 0);
    while (k--) {
        int x;
        cin >> x;
        gone[x - 1] = 1;
        vector<int> lab(n);
        iota(lab.begin(), lab.end(), 0);
        for (int i = 0; i < m; ++i)
            if (!gone[i]) {
                int a = lab[e[i].first], b = lab[e[i].second];
                for (int& v : lab) if (v == a) v = b;
            }
        cout << set<int>(lab.begin(), lab.end()).size() << "\n";
    }
}
