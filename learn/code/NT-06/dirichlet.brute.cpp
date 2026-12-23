#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> f(n + 1), g(n + 1), inv(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> f[i];
    for (int i = 1; i <= n; ++i) cin >> g[i];
    for (int i = 1; i <= n; ++i) {
        ll s = 0;
        for (int d = 1; d <= i; ++d)
            if (i % d == 0) s += f[d] * g[i / d];
        cout << s << " ";
    }
    cout << "\n";
    f[1] = 1;
    for (int i = 1; i <= n; ++i) {
        ll s = 0;
        for (int d = 1; d < i; ++d)
            if (i % d == 0) s += inv[d] * f[i / d];
        inv[i] = (i == 1) - s;
        cout << inv[i] << " ";
    }
    cout << "\n";
}
