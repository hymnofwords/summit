#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        if (__builtin_popcount(mask) != k - 1) continue;
        ll total = 0;
        int start = 0;
        for (int i = 0; i < n; ++i)
            if (i == n - 1 || mask >> i & 1) {
                for (int q = start; q <= i; ++q)
                    for (int r = q + 1; r <= i; ++r) total += a[q] == a[r];
                start = i + 1;
            }
        best = min(best, total);
    }
    cout << best << "\n";
}
