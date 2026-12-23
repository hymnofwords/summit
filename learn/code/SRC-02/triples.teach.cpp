// triples: n values (3 <= n <= 3000) and a number S. Print how many triples of different positions have a total
// of at most S, and the smallest possible |total - S| over all triples.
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
    for (int i = 0; i + 2 < n; ++i) {
        int j = i + 1, k = n - 1;
        while (j < k) {
            ll s = a[i] + a[j] + a[k];
            gap = min(gap, llabs(s - S));
            if (s <= S) { count += k - j; ++j; }
            else --k;
        }
    }
    printf("%lld %lld\n", count, gap);
}
