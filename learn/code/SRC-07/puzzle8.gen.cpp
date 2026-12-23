#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 179424673 + 8);
    vector<int> b = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    int mode = rng() % 3;
    if (mode == 0) shuffle(b.begin(), b.end(), rng);                    // uniformly random: half are unsolvable
    else {
        int moves = mode == 1 ? rng() % 12 : rng() % 60, blank = 8, prev = -1;     // walk away from the goal
        for (int i = 0; i < moves; ++i) {
            vector<int> opts;
            static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
            for (int d = 0; d < 4; ++d) { int r = blank / 3 + dr[d], c = blank % 3 + dc[d]; if (r >= 0 && r < 3 && c >= 0 && c < 3 && r * 3 + c != prev) opts.push_back(r * 3 + c); }
            int to = opts[rng() % opts.size()];
            swap(b[blank], b[to]); prev = blank; blank = to;
        }
    }
    for (int r = 0; r < 3; ++r) printf("%d %d %d\n", b[3 * r], b[3 * r + 1], b[3 * r + 2]);
}
