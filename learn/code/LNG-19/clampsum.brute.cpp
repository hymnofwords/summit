#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, lo, hi;
    scanf("%d %d %d", &n, &lo, &hi);
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        if (x < lo) x = lo;
        if (x > hi) x = hi;
        a[i] = x;
    }
    long long sum = 0;
    int distinct = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i];
        bool first = true;
        for (int j = 0; j < i; ++j) if (a[j] == a[i]) first = false;
        distinct += first;
    }
    printf("%lld\n%d\n", sum, distinct);
}
