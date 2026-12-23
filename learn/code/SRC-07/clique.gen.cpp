#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 1);
    int n = 1 + rng() % 13, pct = rng() % 101;
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) if ((int)(rng() % 100) < pct) e.push_back({i, j});
    printf("%d %d\n", n, (int)e.size());
    for (auto [u, v] : e) printf("%d %d\n", u, v);
}
