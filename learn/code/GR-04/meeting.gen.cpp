#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 308);
    int n = 1 + rng() % 7, m = rng() % 14;
    if (n == 1) m = 0;
    bool tree = rng() % 2;
    vector<array<int, 3>> e;
    if (tree) for (int v = 2; v <= n; ++v) e.push_back({1 + (int)(rng() % (v - 1)), v, 1 + (int)(rng() % 9)});
    for (int i = 0; n > 1 && i < m / 2; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % 9)});
    printf("%d %d\n", n, (int)e.size());
    for (auto& x : e) printf("%d %d %d\n", x[0], x[1], x[2]);
}
