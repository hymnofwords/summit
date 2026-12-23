#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll S;
    scanf("%d %lld", &n, &S);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    ll count = 0, gap = LLONG_MAX;
    for (int i = 0; i + 2 < n; ++i)
        for (int j = i + 1; j + 1 < n; ++j) {
            ll need = S - a[i] - a[j];
            auto first = a.begin() + j + 1;
            auto it = upper_bound(first, a.end(), need);         // values after j that still fit
            count += it - first;
            if (it != first) gap = min(gap, llabs(a[i] + a[j] + *prev(it) - S));
            if (it != a.end()) gap = min(gap, llabs(a[i] + a[j] + *it - S));
        }
    printf("%lld %lld\n", count, gap);
}
