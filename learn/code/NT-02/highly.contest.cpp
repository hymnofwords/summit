// The number with the most divisors up to N, contest version: the same search with a lambda.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll limit;
        scanf("%lld", &limit);
        // [region snippet]
        static const int P[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
        ll bestN = 1, bestD = 1;
        function<void(int, ll, int, ll)> go = [&](int i, ll n, int maxE, ll d) {
            if (d > bestD || (d == bestD && n < bestN)) bestD = d, bestN = n;
            if (i == 15) return;
            ll v = n;
            for (int e = 1; e <= maxE && v <= limit / P[i]; ++e) {
                v *= P[i];
                go(i + 1, v, e, d * (e + 1));
            }
        };
        go(0, 1, 60, 1);
        // [endregion]
        printf("%lld %lld\n", bestN, bestD);
    }
}
