#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// c[k] = min over i + j = k of a[i] + b[j], when BOTH a and b are convex
vector<ll> convexPlusConvex(const vector<ll>& a, const vector<ll>& b) {
    int n = a.size(), m = b.size();
    vector<ll> c{a[0] + b[0]};
    int i = 0, j = 0;
    while (i + 1 < n || j + 1 < m) {
        bool takeA = j + 1 == m || (i + 1 < n && a[i + 1] - a[i] <= b[j + 1] - b[j]);
        if (takeA) ++i;                         // the smaller remaining slope comes first
        else ++j;
        c.push_back(a[i] + b[j]);
    }
    return c;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    for (ll x : convexPlusConvex(a, b)) cout << x << " ";
    cout << "\n";
}
