#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    for (auto& [x, y] : a) cin >> x >> y;
    ll best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<int> d;
        ll s = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) d.push_back(a[i].first), s += a[i].second;
        sort(d.begin(), d.end());
        bool ok = true;
        for (size_t i = 0; i < d.size(); ++i) ok &= d[i] >= (int)i + 1;
        if (ok) best = max(best, s);
    }
    cout << best << "\n";
}
