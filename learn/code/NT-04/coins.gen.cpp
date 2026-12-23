#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    long long k = 1 + rng() % 4;
    long long a = k * (1 + (long long)(rng() % 20)), b = k * (1 + (long long)(rng() % 20));
    long long c = rng() % 600;
    if (rng() % 2) c -= c % k;
    printf("%lld %lld %lld\n", a, b, c);
}
