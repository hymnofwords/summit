#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7121 + 13);
    int n = 1 + rng() % 7;
    vector<string> g(n, string(n, '.'));
    int mode = rng() % 4;
    if (mode == 0) {                                   // a few random cells: often impossible
        int k = rng() % 4;
        for (int i = 0; i < k; ++i) g[rng() % n][rng() % n] = 'Q';
    } else if (mode >= 1) {                            // keep some queens of a real solution
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        for (int tries = 0; tries < 400; ++tries) {
            shuffle(p.begin(), p.end(), rng);
            bool ok = true;
            for (int i = 0; i < n && ok; ++i)
                for (int j = i + 1; j < n; ++j)
                    if (abs(p[i] - p[j]) == j - i) { ok = false; break; }
            if (ok) {
                int keep = rng() % (n + 1);
                for (int y = 0; y < n; ++y) if ((int)(rng() % (n + 1)) < keep) g[y][p[y]] = 'Q';
                break;
            }
        }
        if (mode == 3 && n > 1) g[rng() % n][rng() % n] = 'Q';   // spoil it sometimes
    }
    printf("%d\n", n);
    for (auto& r : g) printf("%s\n", r.c_str());
}
