#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    for (auto& [x, y] : a) cin >> x >> y;
    int best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (mask >> i & 1 && mask >> j & 1) ok &= a[i].second <= a[j].first || a[j].second <= a[i].first;
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    cout << best << "\n";
}
