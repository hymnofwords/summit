#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long K;
    scanf("%d %lld", &n, &K);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    long long count = 0;
    for (int l = 0; l < n; ++l) {
        long long p = 1;
        for (int r = l; r < n; ++r) {            // extend the segment one element at a time and stop once it is too big
            p *= a[r];
            if (p >= K) break;
            ++count;
        }
    }
    printf("%lld\n", count);
}
