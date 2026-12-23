// Trading with a rest day, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    const long long NEG = -(1LL << 60);
    long long holding = NEG, soldToday = NEG, freeMoney = 0;
    // [region snippet]
    for (int i = 0; i < n; ++i) {
        long long p;
        scanf("%lld", &p);
        long long nextHolding = max(holding, freeMoney - p);
        long long nextSoldToday = holding == NEG ? NEG : holding + p;
        long long nextFree = max(freeMoney, soldToday);
        holding = nextHolding;
        soldToday = nextSoldToday;
        freeMoney = nextFree;
    }
    // [endregion]
    printf("%lld\n", max(soldToday, freeMoney));
}
