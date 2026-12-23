#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    int c = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            ll prod = a[i] * a[j], r = (ll)sqrtl((long double)prod);
            while (r * r > prod) --r;
            while ((r + 1) * (r + 1) <= prod) ++r;
            c += r * r == prod;
        }
    printf("%d\n", c);
}
