#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> l(n), r(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &l[i], &r[i]);
    while (q--) {
        long long x;
        scanf("%lld", &x);
        int c = 0;
        for (int i = 0; i < n; ++i) c += l[i] <= x && x <= r[i];
        printf("%d\n", c);
    }
}
