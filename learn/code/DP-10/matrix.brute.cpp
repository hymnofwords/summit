#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    vector<ll> d(n, 0);
    d[0] = 1;
    while (k--) {
        vector<ll> next(n, 0);
        for (auto [a, b] : e) next[b] = (next[b] + d[a]) % 1000000007;
        d = next;
    }
    cout << d[n - 1] << "\n";
}
