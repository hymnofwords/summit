#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    unsigned __int128 sum = 0;
    for (int i = 0; i < n; ++i) {
        long long x = 0;
        for (int j = i; j < n; ++j) { x ^= a[j]; sum += x; }
    }
    printf("%lld\n", (long long)(sum % 1000000007));
}
