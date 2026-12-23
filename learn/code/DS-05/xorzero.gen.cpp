#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3203 + 29);
    int mode = rng() % 3, n = 1 + rng() % 14;
    long long top = mode == 0 ? 1 : mode == 1 ? 7 : (1LL << 30);
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", (long long)(rng() % (top + 1)));
    printf("\n");
}
