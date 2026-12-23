#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q; scanf("%d %d", &n, &q);
    vector<int> c(n); iota(c.begin(), c.end(), 1);
    long long s = 0;
    while (q--) {
        char t; long long a, b; scanf(" %c %lld", &t, &a);
        if (t == 'S') { scanf("%lld", &b); swap(c[(s + a - 1) % n], c[(s + b - 1) % n]); }
        else s = (s + a) % n;
    }
    for (int i = 0; i < n; ++i) printf("%d%c", c[(s + i) % n], i + 1 < n ? ' ' : '\n');
}
