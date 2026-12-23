#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9293 + 89);
    int n = 1 + rng() % 12, m = 1 + rng() % n, mode = rng() % 4;
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? (long long)(rng() % 3) : mode == 1 ? (long long)(rng() % 2000000001) - 1000000000 : mode == 2 ? i : n - i;
        printf("%lld%c", v, i + 1 == n ? '\n' : ' ');
    }
}
