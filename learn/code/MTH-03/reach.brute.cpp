#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll a, d, S;
    scanf("%lld %lld %lld", &a, &d, &S);
    __int128 sum = 0;
    ll n = 0, term = a;
    while (sum < S) { sum += term; term += d; ++n; }
    printf("%lld\n", n);
}
