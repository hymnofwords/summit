#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll w, h;
    scanf("%lld %lld", &w, &h);
    ll g = __gcd(w, h);
    int s = 0;
    for (ll d = 1; d * d <= g; ++d)
        if (g % d == 0) s += d * d == g ? 1 : 2;
    printf("%lld %lld %d\n", g, w / g * (h / g), s);
}
