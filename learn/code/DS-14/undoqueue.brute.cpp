#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    for (int r = 0; r < m; ++r) {
        for (int l = 0;; ++l) {
            bool found = false;                       // try all colourings
            for (int k = 0; k < 1 << n && !found; ++k) {
                found = true;
                for (int i = l; i <= r; ++i) found &= (k >> e[i].first & 1) != (k >> e[i].second & 1);
            }
            if (found) {
                cout << l << " ";
                break;
            }
        }
    }
    cout << "\n";
}
