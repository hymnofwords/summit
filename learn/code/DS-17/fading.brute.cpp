#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    while (q--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1) {
            for (int i = l; i < r; ++i) { ll s = 0; while ((s + 1) * (s + 1) <= a[i]) ++s; a[i] = s; }
        } else if (t == 2) {
            ll m;
            cin >> m;
            for (int i = l; i < r; ++i) a[i] %= m;
        } else if (t == 3) a[l] = r;
        else cout << accumulate(a.begin() + l, a.begin() + r, 0LL) << "\n";
    }
}
