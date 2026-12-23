#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int H = 1 + rng() % 8, W = 1 + rng() % 8;
    vector<pair<int, int>> cells;
    for (int r = 1; r <= H; ++r)
        for (int c = 1; c <= W; ++c)
            if (!(r == 1 && c == 1) && !(r == H && c == W) && rng() % 5 == 0) cells.push_back({r, c});
    shuffle(cells.begin(), cells.end(), rng);
    printf("%d %d %d\n", H, W, (int)cells.size());
    for (auto [r, c] : cells) printf("%d %d\n", r, c);
}
