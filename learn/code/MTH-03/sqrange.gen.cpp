#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 17);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        long long hi = rng() % 3 == 0 ? 2000000 : 30;
        long long l = 1 + rng() % hi, r = l + rng() % (hi - l + 1);
        if (hi > 1000 && r - l > 300000) r = l + rng() % 300000;
        printf("%lld %lld\n", l, r);
    }
}
