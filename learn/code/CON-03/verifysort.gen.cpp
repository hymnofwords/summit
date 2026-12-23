#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 104729 + 3);
    int n = rng() % 8 + 1;
    long long range = rng() % 2 ? 4 : 1000000000;
    vector<long long> a(n);
    for (auto& x : a) x = (long long)(rng() % (2 * range + 1)) - range;
    vector<long long> c = a;
    sort(c.begin(), c.end());
    int style = rng() % 5;
    if (style == 1 && n > 1) { int i = rng() % (n - 1); swap(c[i], c[i + 1]); }    // an adjacent swap
    else if (style == 2) c[rng() % n] += 1;                                        // one value changed
    else if (style == 3) { c = a; shuffle(c.begin(), c.end(), rng); }              // a shuffle
    else if (style == 4) { c = a; sort(c.rbegin(), c.rend()); }                    // sorted the wrong way
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
    for (int i = 0; i < n; ++i) printf("%lld%c", c[i], i + 1 < n ? ' ' : '\n');
}
