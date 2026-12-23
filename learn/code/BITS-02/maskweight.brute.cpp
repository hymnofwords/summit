#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d", &n);
    vector<long long> w(n);
    for (auto& x : w) scanf("%lld", &x);
    scanf("%d", &q);
    while (q--) {
        long long mask, total = 0;
        scanf("%lld", &mask);
        for (int i = 0; i < n; ++i) if (mask >> i & 1) total += w[i];
        printf("%lld\n", total);
    }
}
