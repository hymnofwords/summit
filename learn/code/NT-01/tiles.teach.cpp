// tiles: a floor of w by h cells. Print the side of the largest square tile that covers it exactly,
// how many of those tiles are needed, and how many different square sizes tile it exactly.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll w, h;
    scanf("%lld %lld", &w, &h);
    ll g = gcd(w, h);
    ll tiles = (w / g) * (h / g);
    int sizes = 0;
    for (ll d = 1; d * d <= g; ++d) {
        if (g % d != 0) continue;
        ++sizes;
        if (d != g / d) ++sizes;
    }
    printf("%lld %lld %d\n", g, tiles, sizes);
}
