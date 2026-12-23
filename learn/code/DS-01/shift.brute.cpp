#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    ll pairs = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) pairs += a[j] - a[i] == j - i;
    printf("%lld\n", pairs);
}
