#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int h = R(2, 7), w = R(2, 7), n = R(0, 6);
    set<pair<int, int>> s;
    while (n--) {
        int r = R(0, h - 1), c = R(0, w - 1);
        if ((r || c) && (r != h - 1 || c != w - 1)) s.insert({r, c});
    }
    cout << h << " " << w << " " << s.size() << "\n";
    for (auto [r, c] : s) cout << r << " " << c << "\n";
}
