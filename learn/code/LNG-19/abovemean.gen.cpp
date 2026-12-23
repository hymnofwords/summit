#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8101 + 41);
    int n = 1 + rng() % 12, mode = rng() % 4;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = (long long)(rng() % 7) - 3;
        else if (mode == 1) v = (long long)(rng() % 2000000001) - 1000000000;
        else if (mode == 2) v = 1000000000 - (long long)(rng() % 3);
        else v = -1000000000 + (long long)(rng() % 3);
        printf("%lld%c", v, i + 1 == n ? '\n' : ' ');
    }
}
