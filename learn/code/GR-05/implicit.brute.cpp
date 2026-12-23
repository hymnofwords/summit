#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll prim(int n, function<ll(int, int)> cost) {
    vector<ll> d(n, LLONG_MAX);
    vector<char> in(n, 0);
    d[0] = 0;
    ll total = 0;
    for (int s = 0; s < n; ++s) {
        int b = -1;
        for (int i = 0; i < n; ++i) if (!in[i] && (b < 0 || d[i] < d[b])) b = i;
        in[b] = 1, total += d[b];
        for (int i = 0; i < n; ++i) if (!in[i]) d[i] = min(d[i], cost(b, i));
    }
    return total;
}
int main() {
    int n;
    cin >> n;
    vector<ll> a(n), x(n), y(n);
    for (ll& v : a) cin >> v;
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];
    cout << prim(n, [&](int i, int j) { return a[i] ^ a[j]; }) << " "
         << prim(n, [&](int i, int j) { return abs(x[i] - x[j]) + abs(y[i] - y[j]); }) << "\n";
}
