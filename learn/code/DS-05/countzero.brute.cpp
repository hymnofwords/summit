#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long count = 0;
    for (int l = 0; l < n; ++l) {
        long long s = 0;
        for (int r = l; r < n; ++r) { s += a[r]; count += s == 0; }
    }
    printf("%lld\n", count);
}
