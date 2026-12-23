#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    ll sum = 0;
    for (ll& x : a) { scanf("%lld", &x); sum += x; }
    ll fl = sum / n;                               // floor of the mean
    if (sum % n != 0 && sum < 0) --fl;
    ll above = 0;
    for (ll x : a) if (x > fl) ++above;            // an integer x exceeds the mean exactly when it exceeds the floor
    printf("%lld\n%lld\n", sum, above);
}
