#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5003 + 29);
    int n = 1 + rng() % 16, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = i + 1 + (long long)(rng() % 3);            // a_i = i + small: many equal keys
        else if (mode == 1) v = (long long)(rng() % 9) - 4;
        else v = (rng() % 2 ? 1 : -1) * (long long)(rng() % 1000000001);
        printf("%lld%c", v, i + 1 == n ? '\n' : ' ');
    }
}
