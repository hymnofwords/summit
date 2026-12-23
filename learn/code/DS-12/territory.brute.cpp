#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
vector<ll> a;
vector<int> par;
void build(int l, int r, int p) {
    if (l > r) return;
    int m = l;
    for (int i = l; i <= r; ++i) if (a[i] < a[m]) m = i;
    par[m] = p;
    build(l, m - 1, m);
    build(m + 1, r, m);
}
int main() {
    int n;
    cin >> n;
    a.resize(n);
    par.resize(n);
    for (ll& x : a) cin >> x;
    ll s = 0, d = 0;
    for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) {
        ll lo = *min_element(a.begin() + l, a.begin() + r + 1), hi = *max_element(a.begin() + l, a.begin() + r + 1);
        s = ((s + lo) % MOD + MOD) % MOD;
        d = (d + hi - lo) % MOD;
    }
    build(0, n - 1, -1);
    cout << s << " " << d << "\n";
    for (int p : par) cout << p << " ";
    cout << "\n";
}
