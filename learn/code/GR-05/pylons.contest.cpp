// Pylons on a plane, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &x[i], &y[i]);
    // [region snippet]
    vector<long long> d(n, LLONG_MAX);
    vector<char> used(n, 0);
    d[0] = 0;
    long long total = 0;
    for (int it = 0; it < n; ++it) {
        int v = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (v < 0 || d[i] < d[v])) v = i;
        used[v] = 1;
        total += d[v];
        for (int i = 0; i < n; ++i)
            if (!used[i]) d[i] = min(d[i], llabs(x[v] - x[i]) + llabs(y[v] - y[i]));
    }
    // [endregion]
    printf("%lld\n", total);
}
