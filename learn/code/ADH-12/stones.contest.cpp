#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// add 1 to two neighbouring heaps as often as needed: fewest operations to make all heaps equal, or -1
ll equalise(const vector<ll>& a) {
    int n = a.size();
    vector<ll> slope(n - 1), shift(n - 1);        // operation i is used slope[i] * T + shift[i] times
    ll s = 0, c = 0;
    for (int i = 0; i + 1 < n; ++i) {
        s = 1 - s, c = -a[i] - c;                 // x_i = T - a_i - x_{i-1}
        slope[i] = s, shift[i] = c;
    }
    ll endSlope = 1 - s, endShift = -a[n - 1] - c; // the last heap needs endSlope * T + endShift = 0
    ll T = *max_element(a.begin(), a.end());
    if (endSlope == 0) {
        if (endShift != 0) return -1;              // an invariant is violated
    } else {
        T = -endShift / endSlope;
    }
    for (int i = 0; i + 1 < n; ++i)
        if (slope[i] == 1) {
            if (endSlope == 0) T = max(T, -shift[i]);
        }
    ll total = 0;
    for (int i = 0; i + 1 < n; ++i) {
        ll x = slope[i] * T + shift[i];
        if (x < 0) return -1;
        total += x;
    }
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << equalise(a) << "\n";
}
