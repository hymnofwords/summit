#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    while (k--) {
        int a, b;
        cin >> a >> b;
        --a, --b;
        vector<int> lab(n);
        iota(lab.begin(), lab.end(), 0);
        int found = lab[a] == lab[b] ? 0 : -1;
        for (int i = 0; i < m && found < 0; ++i) {
            int x = lab[e[i].first], y = lab[e[i].second];
            for (int& v : lab) if (v == x) v = y;
            if (lab[a] == lab[b]) found = i + 1;
        }
        cout << found << "\n";
    }
}
