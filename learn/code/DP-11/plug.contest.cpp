#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// number of single loops that visit every free cell exactly once
ll loops(const vector<string>& g) {
    int h = g.size(), w = g[0].size(), lastR = -1, lastC = -1;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            if (g[r][c] == '.') lastR = r, lastC = c;
    if (lastR < 0) return 0;
    map<vector<int>, ll> dp;                              // w + 1 plugs; equal labels = same path piece
    dp[vector<int>(w + 1, 0)] = 1;
    ll answer = 0;
    auto canon = [](vector<int> s) {                      // rename labels in order of appearance
        vector<int> name(64, 0);
        int next = 0;
        for (int& x : s)
            if (x) {
                if (!name[x]) name[x] = ++next;
                x = name[x];
            }
        return s;
    };
    for (int r = 0; r < h; ++r) {
        map<vector<int>, ll> row;                         // new row: shift the profile by one slot
        for (auto& [s, ways] : dp)
            if (s[w] == 0) {
                vector<int> t(w + 1, 0);
                for (int i = 0; i < w; ++i) t[i + 1] = s[i];
                row[t] += ways;
            }
        dp = row;
        for (int c = 0; c < w; ++c) {
            map<vector<int>, ll> next;
            bool down = r + 1 < h && g[r + 1][c] == '.', right = c + 1 < w && g[r][c + 1] == '.';
            for (auto& [s, ways] : dp) {
                int left = s[c], up = s[c + 1];
                auto put = [&](int a, int b, vector<int> t) {
                    t[c] = a, t[c + 1] = b;                // a goes down, b goes right
                    next[canon(t)] += ways;
                };
                if (g[r][c] == '#') {
                    if (!left && !up) next[s] += ways;
                } else if (!left && !up) {
                    if (down && right) put(60, 60, s);     // open a new piece
                } else if (!left || !up) {
                    int x = left + up;
                    if (down) put(x, 0, s);
                    if (right) put(0, x, s);
                } else if (left != up) {                   // join two pieces
                    vector<int> t = s;
                    for (int& y : t)
                        if (y == up) y = left;
                    put(0, 0, t);
                } else if (r == lastR && c == lastC) {     // closing is allowed only at the very end
                    vector<int> t = s;
                    t[c] = t[c + 1] = 0;
                    if (count(t.begin(), t.end(), 0) == w + 1) answer += ways;
                }
            }
            dp = next;
        }
    }
    return answer;
}
// [endregion]
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (string& row : g) cin >> row;                     // '.' free, '#' blocked
    cout << loops(g) << "\n";
}
