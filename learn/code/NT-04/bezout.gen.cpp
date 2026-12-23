#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    long long k = 1 + rng() % 6;
    printf("%lld %lld\n", k * (1 + (long long)(rng() % 60)), k * (1 + (long long)(rng() % 60)));
}
