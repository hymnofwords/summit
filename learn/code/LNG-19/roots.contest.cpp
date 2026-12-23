#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    // [region snippet]
    auto root = [](ll x, int k) {                      // largest r with r^k <= x, by bisection on r
        ll lo = 0, hi = k == 2 ? 1000000000 : 1000000;
        while (lo < hi) {
            ll mid = (lo + hi + 1) / 2;
            __int128 p = 1;
            for (int i = 0; i < k; ++i) p *= mid;
            if (p <= x) lo = mid; else hi = mid - 1;
        }
        return lo;
    };
    while (q--) {
        ll x;
        scanf("%lld", &x);
        printf("%lld %lld\n", root(x, 2), root(x, 3));
    }
    // [endregion]
}
