#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ull> v(n + 1, 0);
    while (m--) {
        int l, r;
        ull x;
        scanf("%d %d %llu", &l, &r, &x);
        for (int i = l; i <= r; ++i) v[i] ^= x;
    }
    ull all = 0, sum = 0, mx = 0;
    for (int i = 1; i <= n; ++i) { all ^= v[i]; sum += v[i]; mx = max(mx, v[i]); }
    printf("%llu %llu %llu\n", all, sum, mx);
}
