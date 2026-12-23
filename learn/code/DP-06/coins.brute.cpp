#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    vector<long double> p(n);
    for (auto& x : p) cin >> x;
    long double total = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long double w = 1;
        for (int i = 0; i < n; ++i) w *= (mask >> i & 1) ? p[i] : 1 - p[i];
        if (__builtin_popcount(mask) >= k) total += w;
    }
    printf("%.10Lf\n", total);
}
