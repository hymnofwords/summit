#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    // [region snippet]
    vector<ll> a(n), b(n), d(n);
    for (ll& x : a) scanf("%lld", &x);
    ll total = 0;
    for (int i = 0; i < n; ++i) { scanf("%lld", &b[i]); total += b[i]; d[i] = a[i] - b[i]; }
    nth_element(d.begin(), d.begin() + k, d.end());            // the k smallest differences come first, in any order
    for (int i = 0; i < k; ++i) total += d[i];
    printf("%lld\n", total);
    // [endregion]
}
