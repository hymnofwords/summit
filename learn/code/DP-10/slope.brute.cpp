#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    vector<ll> v = a;
    sort(v.begin(), v.end());
    vector<ll> d(n, 0);
    for (int i = 0; i < n; ++i) {
        ll best = LLONG_MAX;
        for (int j = 0; j < n; ++j) {
            best = min(best, d[j]);
            d[j] = best + llabs(a[i] - v[j]);
        }
    }
    cout << *min_element(d.begin(), d.end()) << "\n";
}
