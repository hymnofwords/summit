#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n, k;
    scanf("%lld %lld", &n, &k);
    long long total = 1;
    for (int i = 0; i < n; ++i) total *= k;
    long long count = 0;
    for (long long code = 0; code < total; ++code) {
        vector<int> c(n);
        long long x = code;
        for (int i = 0; i < n; ++i) { c[i] = (int)(x % k); x /= k; }
        bool ok = true;
        for (int i = 0; i + 2 < n; ++i) if (c[i] == c[i + 1] && c[i + 1] == c[i + 2]) ok = false;
        count += ok;
    }
    printf("%lld\n", count % 1000000007);
}
