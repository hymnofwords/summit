#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    long long count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (int i = 0; i + 2 < n; ++i) {
            int a = mask >> i & 1, b = mask >> (i + 1) & 1, c = mask >> (i + 2) & 1;
            if (a == b && b == c) ok = false;
        }
        count += ok;
    }
    printf("%lld\n", count % 1000000007);
}
