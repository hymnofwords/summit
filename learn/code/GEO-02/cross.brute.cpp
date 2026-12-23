#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 3>> hs(n), vs(m);
    for (auto& [y, a, b] : hs) cin >> y >> a >> b;
    for (auto& [x, a, b] : vs) cin >> x >> a >> b;
    ll c = 0;
    for (auto& h : hs)
        for (auto& v : vs) c += h[1] <= v[0] && v[0] <= h[2] && v[1] <= h[0] && h[0] <= v[2];
    cout << c << "\n";
}
