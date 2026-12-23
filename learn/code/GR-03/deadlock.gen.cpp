#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000071 + 208);
    int n = 1 + rng() % 8, mode = rng() % 3;
    vector<pair<int, int>> e;
    if (mode == 0) { int m = rng() % 12; for (int i = 0; i < m; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)}); }
    else {                                                   // edges that all go from a lower to a higher rank (acyclic), maybe one backwards
        vector<int> rank(n); iota(rank.begin(), rank.end(), 1); shuffle(rank.begin(), rank.end(), rng);
        int m = rng() % 12;
        for (int i = 0; i < m; ++i) { int a = rng() % n, b = rng() % n; if (rank[a] == rank[b]) continue; if (rank[a] > rank[b]) swap(a, b); e.push_back({a + 1, b + 1}); }
        if (mode == 2 && !e.empty() && rng() % 2) swap(e[0].first, e[0].second);
    }
    printf("%d %d\n", n, (int)e.size());
    for (auto [a, b] : e) printf("%d %d\n", a, b);
}
