// closest: numbers arrive one by one. After each arrival print the smallest gap between two
// numbers seen so far (0 if a value repeats), or -1 while fewer than two numbers have arrived.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
vector<ll> smallestGaps(const vector<ll>& a) {
    set<ll> seen;
    vector<ll> out;
    ll best = -1;                                     // -1 means "no pair yet"
    for (ll x : a) {
        if (seen.count(x)) {
            best = 0;                                 // a repeated value is a pair at distance 0
        } else {
            auto hi = seen.lower_bound(x);            // first element above x (x is not in the set)
            if (hi != seen.end()) {
                ll gap = *hi - x;
                if (best < 0 || gap < best) best = gap;
            }
            if (hi != seen.begin()) {                 // there is an element below x
                ll gap = x - *prev(hi);
                if (best < 0 || gap < best) best = gap;
            }
            seen.insert(x);
        }
        out.push_back(best);
    }
    return out;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    for (ll g : smallestGaps(a)) printf("%lld\n", g);
}
