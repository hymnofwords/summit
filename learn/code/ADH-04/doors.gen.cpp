#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000053 + 89);
    int mode = rng() % 3;
    long long s = 1 + rng() % 60;
    long long n = mode == 0 ? s * s : mode == 1 ? s * s - 1 : 1 + rng() % 4000;
    if (n < 1) n = 1;
    printf("%lld\n", n);
}
