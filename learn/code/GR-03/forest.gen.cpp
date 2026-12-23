#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000063 + 207);
    int n = 1 + rng() % 8, mode = rng() % 3;
    vector<pair<int, int>> e;
    if (mode == 0) { int m = rng() % 6; for (int i = 0; i < m; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)}); }
    else {                                                   // a random forest, then maybe one extra cable
        for (int v = 2; v <= n; ++v) if (rng() % 4) e.push_back({v, 1 + (int)(rng() % (v - 1))});
        if (mode == 2 && rng() % 2) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)});
    }
    shuffle(e.begin(), e.end(), rng);
    printf("%d %d\n", n, (int)e.size());
    for (auto [a, b] : e) printf("%d %d\n", rng() % 2 ? a : b, rng() % 2 ? b : a);
}
