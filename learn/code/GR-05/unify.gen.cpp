#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 1010);
    int n = 1 + rng() % 6, extra = rng() % 4, hi = 2 + rng() % 3;
    vector<array<int, 3>> e;
    map<int, int> used;
    auto pick = [&]() {
        for (;;) {
            int w = 1 + rng() % hi;
            if (used[w] < 6) return ++used[w], w;
        }
    };
    for (int v = 2; v <= n; ++v) e.push_back({v, 1 + (int)(rng() % (v - 1)), pick()});
    for (int i = 0; i < extra && (int)e.size() < 9 && (int)e.size() < 6 * hi; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n), pick()});
    shuffle(e.begin(), e.end(), rng);
    printf("%d %d\n", n, (int)e.size());
    for (auto& x : e) printf("%d %d %d\n", x[0], x[1], x[2]);
}
