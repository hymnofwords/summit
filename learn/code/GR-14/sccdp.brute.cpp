#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> coin(n);
    for (ll& x : coin) cin >> x;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    ll best = 0;
    set<pair<int, int>> seen;
    function<void(int, int)> go = [&](int v, int mask) {
        if (!seen.insert({v, mask}).second) return;
        ll sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sum += coin[i];
        best = max(best, sum);
        for (int to : g[v]) go(to, mask | 1 << to);
    };
    for (int v = 0; v < n; ++v) go(v, 1 << v);
    cout << best << "\n";
}
