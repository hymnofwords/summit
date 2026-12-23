// giftpairs: n prices and a budget T. Count the pairs of different items whose prices add up to at most T,
// and print the largest such total (or the word none when no pair fits).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll T;
    scanf("%d %lld", &n, &T);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    ll count = 0, best = LLONG_MIN;
    int i = 0, j = n - 1;
    while (i < j) {
        ll s = a[i] + a[j];
        if (s <= T) { count += j - i; best = max(best, s); ++i; }
        else --j;
    }
    if (count == 0) printf("0 none\n");
    else printf("%lld %lld\n", count, best);
}
