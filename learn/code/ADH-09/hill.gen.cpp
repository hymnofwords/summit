#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 17);
    int n = 1 + rng() % (rng() % 5 == 0 ? 400 : 30), p = rng() % n;
    vector<long long> h(n);
    h[p] = 1000000;
    for (int i = p - 1; i >= 0; --i) h[i] = h[i + 1] - 1 - (long long)(rng() % 50);
    for (int i = p + 1; i < n; ++i) h[i] = h[i - 1] - 1 - (long long)(rng() % 50);
    printf("%d\n", n);
    for (auto x : h) printf("%lld ", x);
    puts("");
}
