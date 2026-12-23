#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> a(n + 1, 0);
    while (m--) {
        int l, r;
        ll x;
        scanf("%d %d %lld", &l, &r, &x);
        for (int i = l; i <= r; ++i) a[i] += x;
    }
    ll best = LLONG_MIN, total = 0;
    int where = 0;
    for (int i = 1; i <= n; ++i) {
        total += a[i];
        if (a[i] > best) { best = a[i]; where = i; }
    }
    printf("%lld %d %lld\n", best, where, total);
}
