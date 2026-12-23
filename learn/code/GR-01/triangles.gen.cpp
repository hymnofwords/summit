#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4000037 + 5);
    int n = 3 + rng() % 8, pct = rng() % 101;
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) if ((int)(rng() % 100) < pct) e.push_back({i, j});
    shuffle(e.begin(), e.end(), rng);
    printf("%d %d\n", n, (int)e.size());
    for (auto [u, v] : e) { if (rng() % 2) swap(u, v); printf("%d %d\n", u, v); }
}
