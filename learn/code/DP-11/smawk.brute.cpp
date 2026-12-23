#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> x(n), y(m);
    for (ll& v : x) cin >> v;
    for (ll& v : y) cin >> v;
    auto at = [&](int r, int c) { return (x[r] - y[c]) * (x[r] - y[c]); };   // x, y sorted: a Monge matrix
    for (int r = 0; r < n; ++r) {
        int best = 0;
        for (int c = 1; c < m; ++c)
            if (at(r, c) < at(r, best)) best = c;
        cout << best << " ";
    }
    cout << "\n";
}
