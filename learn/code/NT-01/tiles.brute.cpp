#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll w, h;
    scanf("%lld %lld", &w, &h);
    ll best = 1;
    int sizes = 0;
    for (ll s = 1; s <= min(w, h); ++s)
        if (w % s == 0 && h % s == 0) { best = s; ++sizes; }
    printf("%lld %lld %d\n", best, (w / best) * (h / best), sizes);
}
