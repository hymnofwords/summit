// Cheapest score, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, P;
    scanf("%d %d", &n, &P);
    // [region snippet]
    const long long INF = 4e18;
    vector<long long> cheapest(P + 1, INF);
    cheapest[0] = 0;
    for (int i = 0; i < n; ++i) {
        long long c;
        int p;
        scanf("%lld %d", &c, &p);
        for (int j = P; j >= 0; --j)
            if (cheapest[j] < INF) cheapest[min(P, j + p)] = min(cheapest[min(P, j + p)], cheapest[j] + c);
    }
    // [endregion]
    printf("%lld\n", cheapest[P] >= INF ? -1 : cheapest[P]);
}
