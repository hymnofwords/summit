#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        unsigned __int128 s = 0;
        for (int i = l - 1; i < r; ++i) s += a[i];       // exact
        printf("%lld\n", (long long)(s % 1000000007));
    }
}
