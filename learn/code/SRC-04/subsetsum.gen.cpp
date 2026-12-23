#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5113 + 7);
    int n = 1 + rng() % 12;
    long long top = rng() % 5 == 0 ? 1000000000LL : 1 + rng() % 9;
    vector<long long> a(n);
    long long total = 0;
    for (auto& x : a) { x = 1 + (long long)(rng() % top); total += x; }
    long long S = 1 + (long long)(rng() % (total + 2));
    if (rng() % 4 == 0) { S = 0; for (auto x : a) if (rng() % 2) S += x; if (S == 0) S = a[0]; }
    printf("%d %lld\n", n, S);
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
}
