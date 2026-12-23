#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll S;
    scanf("%d %lld", &n, &S);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    ll count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        ll s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) s += a[i];
        count += s == S;
    }
    printf("%lld\n", count);
}
