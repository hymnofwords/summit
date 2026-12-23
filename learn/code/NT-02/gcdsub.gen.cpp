#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4073 + 19);
    int mode = rng() % 3, n = 1 + rng() % 12;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = 1 + rng() % 12;
        else if (mode == 1) v = (rng() % 3 == 0) ? 1 : 2 * (1 + rng() % 30);
        else v = 1 + rng() % 1000000000;
        if (mode == 2 && rng() % 2) v = 536870912LL * (1 + rng() % 1);     // 2^29, many shared factors
        printf(i ? " %lld" : "%lld", v);
    }
    printf("\n");
}
