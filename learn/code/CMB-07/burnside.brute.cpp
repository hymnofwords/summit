#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    set<vector<int>> seen;
    ll total = 0, all = 1;
    for (int i = 0; i < n; ++i) all *= k;
    for (ll code = 0; code < all; ++code) {
        vector<int> v(n);
        ll c = code;
        for (int& x : v) x = c % k, c /= k;
        if (seen.count(v)) continue;
        ++total;
        for (int r = 0; r < n; ++r) rotate(v.begin(), v.begin() + 1, v.end()), seen.insert(v);
    }
    cout << total << "\n";
}
