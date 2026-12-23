#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long m;
    scanf("%d %lld", &n, &m);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    int best = 0;
    for (int l = 0; l < n; ++l) {
        long long s = 0;
        for (int r = l; r < n; ++r) { s += a[r]; if (s % m == 0) best = max(best, r - l + 1); }   // s % m == 0 also for negative s
    }
    printf("%d\n", best);
}
