#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<pair<ll, ll>> f(n);
    for (auto& [p, q] : f) {
        scanf("%lld %lld", &p, &q);
        if (q < 0) { p = -p; q = -q; }
        ll g = __gcd(llabs(p), q);
        p /= g; q /= g;
    }
    sort(f.begin(), f.end());
    int groups = 0, biggest = 0;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && f[j] == f[i]) ++j;
        ++groups;
        biggest = max(biggest, j - i);
        i = j;
    }
    printf("%d %d\n", groups, biggest);
}
