#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000047 + 86);
    int mode = rng() % 4;
    long long n;
    if (mode == 0) { long long s = 1 + rng() % 50; n = s * s + (long long)(rng() % 3) - 1; }
    else if (mode == 1) { long long s = 1 + rng() % 50; n = s * (s + 1) + (long long)(rng() % 3) - 1; }
    else n = 1 + rng() % 3000;
    if (n < 1) n = 1;
    printf("%lld\n", n);
}
