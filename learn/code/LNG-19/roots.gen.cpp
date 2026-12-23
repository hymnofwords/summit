#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8527 + 59);
    int q = 1 + rng() % 8;
    printf("%d\n", q);
    while (q--) {
        ll x;
        int mode = rng() % 5;
        if (mode == 0) x = rng() % 50;
        else if (mode == 1) { ll r = 1 + rng() % 1000000000; x = r * r - (rng() % 2); }
        else if (mode == 2) { ll r = 1 + rng() % 1000000; x = r * r * r - (rng() % 2); }
        else if (mode == 3) x = 1000000000000000000LL - (ll)(rng() % 5);
        else x = (ll)(rng() % 1000000000000000001ULL);
        if (x < 0) x = 0;
        printf("%lld\n", x);
    }
}
