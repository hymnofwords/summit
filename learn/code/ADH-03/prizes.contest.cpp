#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll S, k, M;
    scanf("%lld %lld %lld", &S, &k, &M);
    if (k > M || S < k * (k + 1) / 2) { printf("-1\n"); return 0; }
    vector<ll> a(k);
    for (ll i = 0; i < k; ++i) a[i] = i + 1;
    ll extra = S - k * (k + 1) / 2;
    for (ll i = k - 1; i >= 0 && extra > 0; --i) {            // push the right-hand values up first
        ll room = (M - (k - 1 - i)) - a[i];
        ll d = min(extra, room);
        a[i] += d;
        extra -= d;
    }
    if (extra > 0) { printf("-1\n"); return 0; }
    for (ll i = 0; i < k; ++i) printf("%lld%c", a[i], i + 1 < k ? ' ' : '\n');
}
