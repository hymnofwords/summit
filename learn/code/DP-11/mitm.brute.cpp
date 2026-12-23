#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll cap;
    cin >> n >> cap;
    vector<ll> w(n), v(n);
    for (int i = 0; i < n; ++i) cin >> w[i] >> v[i];
    ll best = 0;
    for (int m = 0; m < (1 << n); ++m) {
        ll a = 0, b = 0;
        for (int i = 0; i < n; ++i)
            if (m >> i & 1) a += w[i], b += v[i];
        if (a <= cap) best = max(best, b);
    }
    cout << best << "\n";
}
