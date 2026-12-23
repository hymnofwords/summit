#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 373587883 + 10);
    int n = 1 + rng() % 14, mode = rng() % 4;
    long long hi = mode == 0 ? 10 : mode == 1 ? 1000 : 1000000000000LL;
    bool negatives = mode == 3;
    printf("%d ", n);
    vector<long long> a(n);
    long long total = 0;
    for (auto& x : a) { x = (long long)(rng() % (hi + 1)); if (negatives && rng() % 2) x = -x; total += x; }
    long long T = (long long)(rng() % (2 * (hi * n + 1))) - hi * n;
    if (rng() % 4 == 0) T = total;
    printf("%lld\n", T);
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
}
