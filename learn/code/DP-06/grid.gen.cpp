#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int h = R(1, 8), w = R(1, 8);
    set<pair<int, int>> b;
    for (int t = R(0, 10); t > 0; --t) {
        int r = R(1, h), c = R(1, w);
        if ((r == 1 && c == 1) || (r == h && c == w)) continue;
        b.insert({r, c});
    }
    cout << h << " " << w << " " << b.size() << "\n";
    for (auto [r, c] : b) cout << r << " " << c << "\n";
}
