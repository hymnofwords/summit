#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 23);
    int n = 1 + rng() % (rng() % 5 == 0 ? 200 : 8), c = rng() % n, mode = rng() % 3;
    vector<string> k(n, string(n, '0'));
    for (int a = 0; a < n; ++a)
        for (int b = 0; b < n; ++b) if (a != b && rng() % 2) k[a][b] = '1';
    if (mode > 0) {                                          // plant a keyholder
        for (int o = 0; o < n; ++o) if (o != c) { k[c][o] = '0'; k[o][c] = '1'; }
        if (mode == 2 && n > 1) {                            // then spoil exactly one relation
            int o = (c + 1 + rng() % (n - 1)) % n;
            if (rng() % 2) k[c][o] = '1'; else k[o][c] = '0';
        }
    }
    printf("%d\n", n);
    for (auto& r : k) puts(r.c_str());
}
