#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int& x : d) cin >> x;
    vector<pair<int, int>> all;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) all.push_back({i, j});
    for (int mask = 0; mask < (1 << all.size()); ++mask) {
        vector<int> got(n, 0);
        for (size_t i = 0; i < all.size(); ++i)
            if (mask >> i & 1) ++got[all[i].first], ++got[all[i].second];
        if (got == d) {
            cout << "YES " << __builtin_popcount(mask) << "\n";
            return 0;
        }
    }
    cout << "NO\n";
}
