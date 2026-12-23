#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long a, L, best = 0;
        scanf("%lld %lld", &a, &L);
        for (long long x = 0; x <= L; ++x) best = max(best, x ^ a);
        printf("%lld\n", best);
    }
}
