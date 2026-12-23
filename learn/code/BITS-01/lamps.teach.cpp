// lamps: n lamps (all 0). m updates "l r x" (1-based, inclusive) xor x into every lamp from l to r.
// Print: the xor of all final values, their sum, and the largest final value.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ull> D(n + 2, 0);
    while (m--) {
        int l, r;
        ull x;
        scanf("%d %d %llu", &l, &r, &x);
        D[l] ^= x;
        D[r + 1] ^= x;
    }
    ull run = 0, all = 0, sum = 0, mx = 0;
    for (int i = 1; i <= n; ++i) {
        run ^= D[i];
        all ^= run;
        sum += run;
        mx = max(mx, run);
    }
    printf("%llu %llu %llu\n", all, sum, mx);
}
