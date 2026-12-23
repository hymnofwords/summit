#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(3, 9), k = R(1, 6);
    vector<pair<int, int>> p;
    for (;;) {
        p.clear();
        for (int i = 0; i < n; ++i) p.push_back({R(-k, k), R(-k, k)});
        bool area = false;
        for (auto [x, y] : p) area |= (ll)(p[1].first - p[0].first) * (y - p[0].second) != (ll)(p[1].second - p[0].second) * (x - p[0].first);
        if (area) break;
    }
    cout << n << "\n";
    for (auto [x, y] : p) cout << x << " " << y << "\n";
    int ax = R(-k, k), ay = R(-k, k), bx, by;
    do bx = R(-k, k), by = R(-k, k); while (bx == ax && by == ay);
    cout << ax << " " << ay << " " << bx << " " << by << "\n";
}
