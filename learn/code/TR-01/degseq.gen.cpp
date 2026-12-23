#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000033 + 42);
    int n = 1 + rng() % 7, mode = rng() % 3;
    vector<int> d(n, 0);
    if (n == 1) d[0] = rng() % 3 == 0;
    else {
        for (int i = 2; i <= n; ++i) { int p = 1 + (int)(rng() % (i - 1)); ++d[p - 1]; ++d[i - 1]; }
        if (mode == 1) { int a = rng() % n, b = rng() % n; ++d[a]; if (d[b] > 0) --d[b]; }
        if (mode == 2) { for (auto& x : d) x = rng() % 4; }
    }
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", d[i], i + 1 < n ? ' ' : '\n');
}
