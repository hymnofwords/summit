#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 573259391 + 11);
    int mode = rng() % 3, n = 1 + rng() % 12;
    long long hi = mode == 0 ? 10 : mode == 1 ? 100 : 1000000000;
    long long total = 0;
    vector<long long> w(n), v(n);
    for (int i = 0; i < n; ++i) { w[i] = 1 + rng() % hi; v[i] = 1 + rng() % hi; total += w[i]; }
    long long W = rng() % (total + 2);
    printf("%d %lld\n", n, W);
    for (int i = 0; i < n; ++i) printf("%lld %lld\n", w[i], v[i]);
}
