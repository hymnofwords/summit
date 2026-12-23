#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    // The total length equals the sum of all merged weights: each merge adds one bit to every letter below it.
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    for (int i = 0; i < n; ++i) { ll x; scanf("%lld", &x); pq.push(x); }
    ll total = 0;
    while (pq.size() > 1) {
        ll a = pq.top(); pq.pop();
        ll b = pq.top(); pq.pop();
        total += a + b;
        pq.push(a + b);
    }
    printf("%lld\n", total);
    // [endregion]
}
