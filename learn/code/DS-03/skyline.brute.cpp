#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> h(n);
    for (auto& x : h) scanf("%lld", &x);
    ll best = 0;
    for (int i = 0; i < n; ++i) {
        ll low = h[i];
        for (int j = i; j < n; ++j) { low = min(low, h[j]); best = max(best, low * (j - i + 1)); }
    }
    printf("%lld\n", best);
}
