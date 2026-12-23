#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000077 + 209);
    int n = 1 + rng() % 9, mode = rng() % 3;
    vector<pair<int, int>> e;
    if (mode == 0) { int m = rng() % 10; for (int i = 0; i < m; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)}); }
    else {                                                   // mostly a tree laid in random order, with one extra cable somewhere
        for (int v = 2; v <= n; ++v) e.push_back({v, 1 + (int)(rng() % (v - 1))});
        shuffle(e.begin(), e.end(), rng);
        if (mode == 2) e.insert(e.begin() + rng() % (e.size() + 1), {1 + (int)(rng() % n), 1 + (int)(rng() % n)});
    }
    printf("%d %d\n", n, (int)e.size());
    for (auto [a, b] : e) printf("%d %d\n", a, b);
}
