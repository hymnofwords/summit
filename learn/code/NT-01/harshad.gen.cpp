#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 7);
    long long hi = rng() % 4 == 0 ? 100000 : 300;
    printf("%lld\n", 1 + (long long)(rng() % hi));
}
