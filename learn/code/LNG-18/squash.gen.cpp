#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3571 + 41);
    int n = 1 + rng() % 12, q = 1 + rng() % 8, mode = rng() % 3;
    auto val = [&]() -> long long {
        if (mode == 0) return (long long)(rng() % 5) - 2;
        if (mode == 1) return (long long)(rng() % 31) - 15;
        return (rng() % 2 ? 1 : -1) * (long long)(rng() % 1000000001);
    };
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", val(), i + 1 == n ? '\n' : ' ');
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) printf("%lld\n", val());
}
