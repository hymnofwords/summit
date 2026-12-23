#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long t; scanf("%d %lld", &n, &t);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long c = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            long long need = t - a[i] - a[j];
            for (int k = j + 1; k < n; ++k) c += a[k] == need;
        }
    printf("%lld\n", c);
}
