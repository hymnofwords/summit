#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (string& row : g) cin >> row;                     // '.' free, '#' blocked
    int total = 0, start = -1;
    for (int i = 0; i < h * w; ++i)
        if (g[i / w][i % w] == '.') {
            ++total;
            if (start < 0) start = i;
        }
    vector<int> used(h * w, 0);
    ll found = 0;
    function<void(int, int)> walk = [&](int v, int seen) {
        int r = v / w, c = v % w;
        for (auto [dr, dc] : {pair{1, 0}, pair{-1, 0}, pair{0, 1}, pair{0, -1}}) {
            int a = r + dr, b = c + dc;
            if (a < 0 || b < 0 || a >= h || b >= w || g[a][b] != '.') continue;
            int u = a * w + b;
            if (u == start && seen == total && total > 2) ++found;
            if (!used[u]) used[u] = 1, walk(u, seen + 1), used[u] = 0;
        }
    };
    if (start >= 0) used[start] = 1, walk(start, 1);
    cout << found / 2 << "\n";                           // each loop was walked in both directions
}
