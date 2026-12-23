#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 31);
    int n = 1 + rng() % 12, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = (long long)(rng() % 30);                         // many repeats
        else if (mode == 1) v = (long long)(rng() % 2001) - 1000;
        else v = (rng() % 2 ? 1 : -1) * (long long)(rng() % 1000000001);
        printf("%lld%c", v, i + 1 == n ? '\n' : ' ');
    }
}
