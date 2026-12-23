#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll c;
    cin >> n >> c;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        ll total = 0, block = 0;
        for (int i = 0; i < n; ++i) {
            block += a[i];
            if (i == n - 1 || mask >> i & 1) total += block * block + c, block = 0;
        }
        best = min(best, total);
    }
    cout << best << "\n";
}
