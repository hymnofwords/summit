#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 1);
    int n = 1 + rng() % 12;
    long long top = (rng() % 4 == 0) ? 1000000000LL : 1 + rng() % 9;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", 1 + (long long)(rng() % top), i + 1 < n ? ' ' : '\n');
}
