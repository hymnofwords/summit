#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7949 + 47);
    int n = 1 + rng() % 7, q = 1 + rng() % 7, mode = rng() % 3;
    long long lo = mode == 1 ? -1000000000 : 0, hi = mode == 1 ? 1000000000 : mode == 0 ? 8 : 3;
    auto pick = [&]() { return lo + (long long)(rng() % (hi - lo + 1)); };
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; ++i) {
        long long a = pick(), b = pick();
        if (a > b) swap(a, b);
        printf("%lld %lld\n", a, b);
    }
    for (int i = 0; i < q; ++i) printf("%lld%c", pick(), i + 1 == q ? '\n' : ' ');
}
