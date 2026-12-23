#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    ll g;
    cin >> g;
    // [region snippet]
    ll sum = accumulate(a.begin(), a.end(), 0LL);              // 0LL: add as long long
    int mx = max_element(a.begin(), a.end()) - a.begin();      // first index of the maximum
    int mn = min_element(a.begin(), a.end()) - a.begin();      // first index of the minimum
    int cnt = count_if(a.begin(), a.end(), [&](ll x) { return x >= g; });
    int first = find_if(a.begin(), a.end(), [&](ll x) { return x >= g; }) - a.begin();
    if (first == n) first = -1;                                // "not found" is the end position
    bool up = is_sorted(a.begin(), a.end());                   // never goes down
    int run = 0, best = 0;                                     // longest run of x >= g
    for (ll x : a) {
        run = (x >= g) ? run + 1 : 0;
        best = max(best, run);
    }
    // [endregion]
    cout << sum << '\n' << a[mx] << ' ' << mx << '\n' << a[mn] << ' ' << mn << '\n'
         << cnt << '\n' << first << '\n' << (up ? "YES" : "NO") << '\n' << best << '\n';
    reverse(a.begin(), a.end());
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ' ' : '\n');
}
