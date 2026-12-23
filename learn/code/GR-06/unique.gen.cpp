#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 31);
    int n = 1 + rng() % 7;
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1);
    shuffle(perm.begin(), perm.end(), rng);
    vector<pair<int, int>> e;
    int chain = rng() % 10;                                  // 0..9: the chance, out of 10, that each neighbouring pair gets a requirement
    for (int i = 0; i + 1 < n; ++i)
        if ((int)(rng() % 10) < chain || chain == 9) e.push_back({perm[i], perm[i + 1]});
    for (int extra = rng() % 4; extra > 0 && n >= 2; --extra) {
        int x = rng() % n, y = rng() % n;
        if (x == y) continue;
        if (x > y) swap(x, y);
        e.push_back({perm[x], perm[y]});
    }
    shuffle(e.begin(), e.end(), rng);
    printf("%d %d\n", n, (int)e.size());
    for (auto [a, b] : e) printf("%d %d\n", a, b);
}
