#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long count = 0;
    for (int l = 0; l < n; ++l) {
        long long x = 0;
        for (int r = l; r < n; ++r) { x ^= a[r]; count += x == 0; }
    }
    printf("%lld\n", count);
}
