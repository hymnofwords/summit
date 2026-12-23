#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> w(n);
    for (ll& y : w) cin >> y;
    vector<vector<int>> child(n);
    for (int i = 1; i < n; ++i) {
        int p;
        cin >> p;                                         // parent of vertex i is smaller than i
        child[p].push_back(i);
    }
    ll best = LLONG_MIN;
    for (int m = 1; m < (1 << n); m += 2) {
        if (__builtin_popcount(m) != k) continue;
        bool ok = true;
        ll total = 0;
        for (int p = 0; p < n; ++p) {
            if (m >> p & 1) total += w[p];
            for (int c : child[p])
                if ((m >> c & 1) && !(m >> p & 1)) ok = false;
        }
        if (ok) best = max(best, total);
    }
    cout << best << "\n";
}
