#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 19);
    int T = 1 + rng() % 6;
    printf("%d\n", T);
    while (T--) printf("%lld\n", rng() % 3 == 0 ? (long long)(rng() % 1000000000000000000LL) + 1 : (long long)(rng() % 50) + 1);
}
