#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll S;
    scanf("%d %lld", &n, &S);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    ll count = 0, gap = LLONG_MAX;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) {
                ll s = a[i] + a[j] + a[k];
                count += s <= S;
                gap = min(gap, llabs(s - S));
            }
    printf("%lld %lld\n", count, gap);
}
