#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll c;
    cin >> n >> c;
    vector<ll> h(n), d(n, 0);
    for (auto& x : h) cin >> x;
    for (int i = 1; i < n; ++i) {
        d[i] = LLONG_MAX;
        for (int j = 0; j < i; ++j) d[i] = min(d[i], d[j] + (h[i] - h[j]) * (h[i] - h[j]) + c);
    }
    cout << d[n - 1] << "\n";
}
