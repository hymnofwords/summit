#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Op { char kind; int line; char letter; };

// O(rounds * R * C): count the letters left in each line, peel lines with one kind.
bool solve(const vector<string>& g, vector<Op>& ops) {
    int R = ssize(g), C = ssize(g[0]), L = R + C;
    vector<array<int, 27>> cnt(L);                       // slot 26 counts bare cells
    auto id = [](char ch) { return ch == '.' ? 26 : ch - 'A'; };
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) { ++cnt[r][id(g[r][c])]; ++cnt[R + c][id(g[r][c])]; }
    vector<bool> gone(L);
    ops.clear();
    for (bool progress = true; progress;) {
        progress = false;
        for (int x = 0; x < L; ++x) {
            if (gone[x] || cnt[x][26]) continue;
            int kinds = 0, k = 0;
            for (int i = 0; i < 26; ++i) if (cnt[x][i]) { ++kinds; k = i; }
            if (kinds != 1) continue;
            gone[x] = progress = true;
            ops.push_back({x < R ? 'R' : 'C', (x < R ? x : x - R) + 1, char('A' + k)});
            for (int y = x < R ? R : 0; y < (x < R ? L : R); ++y)     // crossing lines
                if (!gone[y]) --cnt[y][k];
        }
    }
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            if (!gone[r] && !gone[R + c] && g[r][c] != '.') return false;
    ranges::reverse(ops);
    return true;
}
// [endregion]

#ifndef NO_MAIN
int main() {
    int R, C;
    cin >> R >> C;
    vector<string> g(R);
    for (auto& row : g) cin >> row;
    vector<Op> ops;
    if (!solve(g, ops)) { puts("NO"); return 0; }
    printf("YES\n%zu\n", ops.size());
    for (auto [k, i, ch] : ops) printf("%c %d %c\n", k, i, ch);
}
#endif
