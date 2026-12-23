#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 1);
    int n = rng() % 8 + 1;
    int range = rng() % 2 ? 3 : 1000000000;
    vector<long long> a(n);
    for (auto& x : a) x = (long long)(rng() % (2 * range + 1)) - range;
    vector<long long> b = a;
    int style = rng() % 5;
    if (style == 1 && !b.empty()) b[rng() % b.size()] += 1;                     // one value differs
    else if (style == 2) { int extra = rng() % 3 + 1; for (int i = 0; i < extra; ++i) b.push_back((long long)(rng() % 5)); }   // b longer
    else if (style == 3 && b.size() > 1) b.resize(rng() % (b.size() - 1) + 1);  // b is a prefix
    else if (style == 4) for (auto& x : b) x = (long long)(rng() % (2 * range + 1)) - range;   // unrelated
    printf("%d %d\n", n, (int)b.size());
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
    for (size_t i = 0; i < b.size(); ++i) printf("%lld%c", b[i], i + 1 < b.size() ? ' ' : '\n');
}
