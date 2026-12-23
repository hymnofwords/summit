#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int s = int(rng() % 9) - 4;
    set<pair<int, int>> p;
    for (int i = 1 + rng() % 4; i > 0; --i) {
        int x = int(rng() % 11) - 5, y = rng() % 3;
        p.insert({x, y});
        p.insert({s - x, y});
    }
    if (rng() % 2) p.insert({int(rng() % 11) - 5, int(rng() % 3)});
    cout << p.size() << '\n';
    for (auto [x, y] : p) cout << x << ' ' << y << '\n';
}
