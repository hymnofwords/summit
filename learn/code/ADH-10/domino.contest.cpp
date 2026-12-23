#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// two cells are removed from an h x w board (h, w >= 2); tile the rest with dominoes if possible
vector<pair<int, int>> tileWithHoles(int h, int w, int a, int b) {       // cells numbered r * w + c
    if (h * w % 2 || (a / w + a % w) % 2 == (b / w + b % w) % 2) return {};
    bool flip = h % 2;                                                   // the cycle needs an even side
    int R = flip ? w : h, C = flip ? h : w;
    auto id = [&](int r, int c) { return flip ? c * w + r : r * w + c; };
    vector<int> cycle;
    for (int r = 0; r < R; ++r)                                          // snake, leaving column 0 free
        for (int i = 1; i < C; ++i) cycle.push_back(id(r, r % 2 ? C - i : i));
    for (int r = R - 1; r >= 0; --r) cycle.push_back(id(r, 0));          // return up column 0
    int n = cycle.size();
    int pa = find(cycle.begin(), cycle.end(), a) - cycle.begin();
    int pb = find(cycle.begin(), cycle.end(), b) - cycle.begin();
    if (pa > pb) swap(pa, pb);
    vector<pair<int, int>> out;
    for (int i = pa + 1; i + 1 < pb; i += 2) out.push_back({cycle[i], cycle[i + 1]});
    for (int i = pb + 1; i + 1 < pa + n; i += 2) out.push_back({cycle[i % n], cycle[(i + 1) % n]});
    return out;
}
// [endregion]
int main() {
    int h, w, a, b;
    cin >> h >> w >> a >> b;
    auto t = tileWithHoles(h, w, a, b);
    if (t.empty() && h * w > 2) { cout << "NO\n"; return 0; }
    vector<int> used(h * w, 0);
    ++used[a], ++used[b];
    bool ok = true;
    for (auto [x, y] : t) {
        ++used[x], ++used[y];
        ok &= abs(x / w - y / w) + abs(x % w - y % w) == 1;
    }
    for (int u : used) ok &= u == 1;
    cout << (ok ? "YES" : "NO") << "\n";
}
