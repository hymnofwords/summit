#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll n;
    int q;
    cin >> n >> q;
    vector<int> a(n), used(n + 1, 0);
    while (q--) {
        int type;
        ll x;
        cin >> type >> x;
        if (type == 1) {
            ll r;
            int c;
            cin >> r >> c;
            for (ll i = x; i < r; ++i) { a[i] = c; if (c == 0) used[i] = 1; }
        } else if (type == 2) cout << count(a.begin(), a.end(), (int)x) << "\n";
        else {
            cout << a[x] << " ";
            while (used[x]) ++x;
            cout << x << "\n";
        }
    }
}
