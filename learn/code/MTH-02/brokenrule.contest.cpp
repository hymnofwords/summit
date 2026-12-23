#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k;
    int n;
    scanf("%lld %d", &k, &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    for (int i = 0; i + 1 < n; ++i) {
        // the same rule written as its equivalent "not a multiple, or larger"
        if (!(a[i] % k != 0 || a[i + 1] > a[i])) {
            printf("%d\n", i + 1);
            return 0;
        }
    }
    puts("0");
}
