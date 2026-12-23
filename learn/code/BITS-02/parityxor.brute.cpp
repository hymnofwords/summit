#include <bits/stdc++.h>
using namespace std;
int bits(long long x) { int c = 0; while (x) { x &= x - 1; ++c; } return c; }
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long pairs = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) pairs += bits(a[i] ^ a[j]) % 2;
    printf("%lld\n", pairs);
}
