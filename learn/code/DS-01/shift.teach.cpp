// shift: n values a[0..n-1]. Count pairs i < j with a[j] - a[i] == j - i.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    map<ll, ll> seen;
    ll pairs = 0;
    for (int i = 0; i < n; ++i) {
        ll a;
        scanf("%lld", &a);
        pairs += seen[a - i]++;                  // earlier items with the same key a - i
    }
    printf("%lld\n", pairs);
}
