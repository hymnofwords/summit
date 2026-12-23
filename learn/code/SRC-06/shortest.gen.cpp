#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4001 + 9);
    int mode = rng() % 3, n = 1 + rng() % 12;
    long long maxv = mode == 0 ? 3 : mode == 1 ? 9 : 1000000000;
    vector<long long> a(n);
    long long total = 0;
    for (auto& v : a) { v = (long long)(rng() % (maxv + 1)); total += v; }
    long long S = 1 + (long long)(rng() % (total + 3));        // sometimes more than the total: answer -1
    printf("%d %lld\n", n, S);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", a[i]);
    printf("\n");
}
