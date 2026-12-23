#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000033 + 102);
    int n = 1 + rng() % 9;
    vector<long long> a(n);
    set<long long> used;
    for (auto& x : a) { do x = (long long)(rng() % 40) - 20; while (!used.insert(x).second); }
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
}
