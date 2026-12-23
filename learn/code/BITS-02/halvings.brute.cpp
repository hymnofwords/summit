#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    long long total = 0, best = 1;
    for (int i = 0; i < n; ++i) {
        long long a;
        scanf("%lld", &a);
        long long p = 1;
        while (a % 2 == 0) { a /= 2; ++total; p *= 2; }     // the plain game
        best = max(best, p);
    }
    printf("%lld %lld\n", total, best);
}
