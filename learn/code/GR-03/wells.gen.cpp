#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000029 + 202);
    int n = 1 + rng() % 9, m = rng() % 14, k = 1 + rng() % n;
    long long d = rng() % 4 == 0 ? 1000000000LL : (long long)(rng() % 5);
    vector<int> v(n);
    iota(v.begin(), v.end(), 1);
    shuffle(v.begin(), v.end(), rng);
    printf("%d %d %d %lld\n", n, m, k, d);
    for (int i = 0; i < k; ++i) printf("%d%c", v[i], i + 1 < k ? ' ' : '\n');
    for (int i = 0; i < m; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
