#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 18);
    int h = 1 + rng() % 4, w = 1 + rng() % 4;
    printf("%d %d\n", h, w);
    vector<int> p(h * w);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) printf("%d%c", p[r * w + c], c + 1 < w ? ' ' : '\n');
}
