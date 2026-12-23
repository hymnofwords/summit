#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 86028121 + 6);
    int h = 2 + rng() % 4, w = 2 + rng() % 4, L = 1 + rng() % 12, wallPct = rng() % 40;
    vector<string> g(h, string(w, '.'));
    for (auto& row : g) for (char& ch : row) if ((int)(rng() % 100) < wallPct) ch = '#';
    int s = rng() % (h * w), t = rng() % (h * w);
    while (t == s) t = rng() % (h * w);
    g[s / w][s % w] = 'S'; g[t / w][t % w] = 'T';
    printf("%d %d %d\n", h, w, L);
    for (auto& row : g) printf("%s\n", row.c_str());
}
