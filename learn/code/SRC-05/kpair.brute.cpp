#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    vector<ll> a(n), b(m), s, p;
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    for (ll x : a) for (ll y : b) s.push_back(x + y), p.push_back(x * y);
    sort(s.begin(), s.end());
    sort(p.begin(), p.end());
    cout << s[k - 1] << " " << p[k - 1] << "\n";
}
