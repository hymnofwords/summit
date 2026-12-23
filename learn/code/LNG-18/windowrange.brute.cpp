#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    ll total = 0;
    for (int i = 0; i + k <= n; ++i) {
        int lo = a[i], hi = a[i];
        for (int j = i; j < i + k; ++j) { lo = min(lo, a[j]); hi = max(hi, a[j]); }
        total += (ll)hi - lo;
    }
    printf("%lld\n", total);
}
