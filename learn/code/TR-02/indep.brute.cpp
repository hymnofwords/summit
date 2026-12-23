// Brute force: try every set of towns.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> val(n);
    for (auto& x : val) cin >> x;
    vector<pair<int, int>> e;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        e.push_back({a - 1, b - 1});
    }
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (auto [a, b] : e)
            if ((mask >> a & 1) && (mask >> b & 1)) ok = false;
        if (!ok) continue;
        long long s = 0;
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) s += val[v];
        best = max(best, s);
    }
    cout << best << "\n";
}
