#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll D;
    scanf("%d %lld", &n, &D);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    int longest = 0;
    ll count = 0;
    for (int l = 0; l < n; ++l) {
        ll mx = a[l], mn = a[l];
        for (int r = l; r < n; ++r) {
            mx = max(mx, a[r]); mn = min(mn, a[r]);
            if (mx - mn <= D) { ++count; longest = max(longest, r - l + 1); }
        }
    }
    printf("%d %lld\n", longest, count);
}
