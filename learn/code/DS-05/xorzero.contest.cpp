// Matching switches, contest version: sort the prefix XORs and add c(c-1)/2 for each group.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> p(n + 1, 0);
    for (int i = 1; i <= n; ++i) { ll x; scanf("%lld", &x); p[i] = p[i - 1] ^ x; }
    // [region snippet]
    sort(p.begin(), p.end());
    ll count = 0;
    for (int i = 0, j; i <= n; i = j) {
        j = i;
        while (j <= n && p[j] == p[i]) ++j;
        count += (ll)(j - i) * (j - i - 1) / 2;
    }
    // [endregion]
    printf("%lld\n", count);
}
