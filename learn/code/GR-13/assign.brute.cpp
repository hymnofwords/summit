#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<vector<ll>> c(n, vector<ll>(n));
    for (auto& r : c)
        for (ll& x : r) cin >> x;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll best = LLONG_MAX;
    do {
        ll s = 0;
        for (int i = 0; i < n; ++i) s += c[i][p[i]];
        best = min(best, s);
    } while (next_permutation(p.begin(), p.end()));
    cout << best << "\n";
}
