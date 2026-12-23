#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> a(n), b(m);
    for (ll& x : a) scanf("%lld", &x);
    for (ll& x : b) scanf("%lld", &x);
    set<ll> either, both;
    for (ll x : a) either.insert(x);
    for (ll x : b) either.insert(x);
    for (ll x : a) for (ll y : b) if (x == y) both.insert(x);
    ll gap = LLONG_MAX, less = 0;
    for (ll x : a) for (ll y : b) { gap = min(gap, llabs(x - y)); less += x < y; }
    printf("%zu %zu %lld %lld\n", either.size(), both.size(), gap, less);
}
