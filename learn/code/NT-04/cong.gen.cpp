#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    long long m = 1 + rng() % 80;
    printf("%lld %lld %lld\n", (long long)(rng() % m), (long long)(rng() % m), m);
}
