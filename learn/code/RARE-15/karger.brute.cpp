#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll cutWeight(const vector<vector<ll>>& w, int mask) {
    ll s = 0;
    for (size_t a = 0; a < w.size(); ++a)
        for (size_t b = 0; b < w.size(); ++b)
            if ((mask >> a & 1) && !(mask >> b & 1)) s += w[a][b];
    return s;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<ll>> w(n, vector<ll>(n, 0));
    while (m--) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        if (a != b) w[a][b] += c, w[b][a] += c;
    }
    ll best = LLONG_MAX;
    for (int mask = 2; mask < (1 << n); mask += 2) best = min(best, cutWeight(w, mask));
    cout << best << "\n";
}
