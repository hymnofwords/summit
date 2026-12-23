#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region snippet]
int main() {
    int n;
    scanf("%d", &n);
    multiset<ll> s;
    ll best = -1;
    for (int i = 0; i < n; ++i) {
        ll x;
        scanf("%lld", &x);
        auto it = s.insert(x);                        // insert returns an iterator to the new element
        if (it != s.begin()) {
            ll g = x - *prev(it);
            if (best < 0 || g < best) best = g;
        }
        if (next(it) != s.end()) {
            ll g = *next(it) - x;
            if (best < 0 || g < best) best = g;
        }
        printf("%lld\n", best);
    }
}
// [endregion]
