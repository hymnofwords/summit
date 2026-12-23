#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 122949823 + 7);
    int h, w;
    do { h = 1 + rng() % 5; w = 1 + rng() % 5; } while (h * w > 20);
    int wallPct = rng() % 45;
    vector<string> g(h, string(w, '.'));
    for (auto& row : g) for (char& ch : row) if ((int)(rng() % 100) < wallPct) ch = '#';
    int s = rng() % (h * w);
    g[s / w][s % w] = 'S';
    printf("%d %d\n", h, w);
    for (auto& row : g) printf("%s\n", row.c_str());
}
