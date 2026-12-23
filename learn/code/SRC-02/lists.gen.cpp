#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9001 + 17);
    int n = 1 + rng() % 9, m = 1 + rng() % 9, mode = rng() % 3;
    auto make = [&](int cnt) {
        vector<long long> v(cnt);
        for (auto& x : v) x = mode == 2 ? (long long)(rng() % 2000000001ULL) - 1000000000LL : (long long)(rng() % 10) - 4;
        sort(v.begin(), v.end());
        return v;
    };
    auto a = make(n), b = make(m);
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
    for (int i = 0; i < m; ++i) printf("%lld%c", b[i], i + 1 < m ? ' ' : '\n');
}
