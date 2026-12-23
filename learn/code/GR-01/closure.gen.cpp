#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5000011 + 6);
    int n = 1 + rng() % 8, pct = rng() % 40, q = 1 + rng() % 12;
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) if ((int)(rng() % 100) < pct) e.push_back({i, j});
    printf("%d %d %d\n", n, (int)e.size(), q);
    for (auto [u, v] : e) printf("%d %d\n", u, v);
    for (int i = 0; i < q; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
