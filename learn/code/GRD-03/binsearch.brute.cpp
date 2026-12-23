#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        if (__builtin_popcount(mask) >= k) continue;
        ll sum = 0, worst = 0;
        for (int i = 0; i < n; ++i) {
            sum += a[i];
            worst = max(worst, sum);
            if (mask >> i & 1) sum = 0;
        }
        best = min(best, worst);
    }
    cout << best << "\n";
}
