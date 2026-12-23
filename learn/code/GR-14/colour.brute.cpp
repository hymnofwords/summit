#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int l, r, m;
    cin >> l >> r >> m;
    map<int, int> deg;
    int D = 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        D = max({D, ++deg[u], ++deg[-1 - v]});
    }
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> g(k);
    for (auto& [u, v] : g) cin >> u >> v;
    ll p = 0, q = 1;
    for (int s = 1; s < 1 << n; ++s) {
        ll in = 0, c = popcount((unsigned)s);
        for (auto [u, v] : g) in += (s >> u & 1) && (s >> v & 1);
        if (in * q > p * c) p = in, q = c;
    }
    ll d = gcd(p, q);
    cout << D << " " << p / d << "/" << q / d << "\n";
}
