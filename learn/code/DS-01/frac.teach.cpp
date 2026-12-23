// frac: n fractions p / q (q is not 0). Print how many different values they take and the size of the biggest group of equal fractions.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    map<pair<ll, ll>, int> groups;
    for (int i = 0; i < n; ++i) {
        ll p, q;
        scanf("%lld %lld", &p, &q);
        if (q < 0) { p = -p; q = -q; }
        ll g = gcd(llabs(p), q);
        ++groups[{p / g, q / g}];
    }
    int biggest = 0;
    for (auto& [key, c] : groups) biggest = max(biggest, c);
    printf("%d %d\n", (int)groups.size(), biggest);
}
