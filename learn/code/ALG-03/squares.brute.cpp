#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    ll c = 0;
    for (int s = 1; s < 1 << n; ++s) {
        map<int, int> e;
        for (int i = 0; i < n; ++i) if (s >> i & 1) {
            int v = a[i];
            for (int p = 2; p <= v; ++p) while (v % p == 0) v /= p, e[p] ^= 1;
        }
        bool ok = true;
        for (auto [p, x] : e) ok &= !x;
        c += ok;
    }
    cin >> m;
    ll d = 0;
    vector<int> side(m + 1, 0);
    function<void(int)> go = [&](int v) {
        if (v > m) { ++d; return; }
        for (int s = 0; s < 3; ++s) {
            bool ok = true;
            if (s) for (int u = 2; u < v; ++u) if (side[u] && side[u] != s && gcd(u, v) > 1) ok = false;
            if (ok) side[v] = s, go(v + 1);
        }
        side[v] = 0;
    };
    go(2);
    cout << c << " " << d << "\n";
}
