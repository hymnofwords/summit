#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<long long> v(n);
    for (auto& x : v) scanf("%lld", &x);
    sort(v.begin(), v.end());
    long long bm = 0, bp = 0;
    for (int i = 0; i < n; ++i) {
        if (i && v[i] == v[i - 1]) continue;
        long long m = v[i] * (n - i);
        if (m > bm) { bm = m; bp = v[i]; }
    }
    printf("%lld %lld\n", bm, bp);
}
