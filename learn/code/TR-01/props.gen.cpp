#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 41);
    int n = 1 + rng() % 8, mode = rng() % 4;
    vector<pair<int, int>> e;
    if (mode < 2) {                                  // a real tree, possibly with one change
        for (int i = 2; i <= n; ++i) e.push_back({1 + (int)(rng() % (i - 1)), i});
        if (mode == 1 && !e.empty()) { int k = rng() % e.size(); e[k] = {1 + (int)(rng() % n), 1 + (int)(rng() % n)}; }
    } else {
        int m = rng() % (n + 2);
        for (int i = 0; i < m; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)});
    }
    printf("%d %d\n", n, (int)e.size());
    for (auto [a, b] : e) printf("%d %d\n", a, b);
}
