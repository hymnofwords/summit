#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7001 + 37);
    const char* names[] = {"a", "b", "ab", "ba", "zed", "Zed", "m1"};
    int pool = 1 + rng() % 7, n = 1 + rng() % 12, wide = rng() % 2;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v = wide ? (long long)(rng() % 2000000001) - 1000000000 : (long long)(rng() % 7) - 3;
        printf("%s %lld\n", names[rng() % pool], v);
    }
}
