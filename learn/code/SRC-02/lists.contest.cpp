#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> a(n), b(m);
    for (ll& x : a) scanf("%lld", &x);
    for (ll& x : b) scanf("%lld", &x);
    vector<ll> u;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(u));
    ll either = unique(u.begin(), u.end()) - u.begin();
    vector<ll> ua = a, ub = b;
    ua.erase(unique(ua.begin(), ua.end()), ua.end());
    ub.erase(unique(ub.begin(), ub.end()), ub.end());
    vector<ll> common;
    set_intersection(ua.begin(), ua.end(), ub.begin(), ub.end(), back_inserter(common));
    ll gap = LLONG_MAX, less = 0;
    for (ll x : a) {
        auto it = lower_bound(b.begin(), b.end(), x);
        if (it != b.end()) gap = min(gap, *it - x);
        if (it != b.begin()) gap = min(gap, x - *prev(it));
        less += b.end() - upper_bound(b.begin(), b.end(), x);     // values of b strictly greater than x
    }
    printf("%lld %zu %lld %lld\n", either, common.size(), gap, less);
}
