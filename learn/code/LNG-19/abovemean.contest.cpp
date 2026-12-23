#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<ll> a(n);
    ll sum = 0;
    for (auto& x : a) { scanf("%lld", &x); sum += x; }
    ll above = count_if(a.begin(), a.end(), [&](ll x) { return x * n > sum; });
    printf("%lld\n%lld\n", sum, above);
    // [endregion]
}
