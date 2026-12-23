// Best xor under a limit, contest version: only 62 candidates for x.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll a, L;
        scanf("%lld %lld", &a, &L);
        // [region snippet]
        // x <= L means x = L, or x agrees with L above some bit i where L has 1 and x has 0; below i the bits are free.
        ll best = L ^ a;
        for (int i = 0; i <= 60; ++i) {
            if (!(L >> i & 1)) continue;
            ll high = (L >> (i + 1)) << (i + 1);                 // L's bits above i
            ll low = ~a & ((1LL << i) - 1);                      // free bits chosen to be the opposite of a's bits
            best = max(best, (high | low) ^ a);
        }
        // [endregion]
        printf("%lld\n", best);
    }
}
