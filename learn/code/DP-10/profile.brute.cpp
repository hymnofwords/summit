#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& r : g) cin >> r;
    function<ll(int)> go = [&](int at) -> ll {
        if (at == h * w) return 1;
        int r = at / w, c = at % w;
        if (g[r][c] != '.') return go(at + 1);
        ll total = 0;
        g[r][c] = '#';
        for (auto [y, x] : {pair(r, c + 1), pair(r + 1, c)})
            if (y < h && x < w && g[y][x] == '.') {
                g[y][x] = '#';
                total += go(at + 1);
                g[y][x] = '.';
            }
        g[r][c] = '.';
        return total;
    };
    cout << go(0) % 1000000007 << "\n";
}
