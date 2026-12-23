#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long limit;
        scanf("%lld", &limit);
        long long bestN = 1, bestD = 1;
        for (long long n = 1; n <= limit; ++n) {
            long long d = 0;
            for (long long k = 1; k <= n; ++k) d += n % k == 0;
            if (d > bestD) bestD = d, bestN = n;
        }
        printf("%lld %lld\n", bestN, bestD);
    }
}
