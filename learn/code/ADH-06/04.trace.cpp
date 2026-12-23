#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 5;
    vector<pair<int, int>> e{{1, 2}, {1, 3}, {2, 3}, {3, 4}, {3, 5}, {4, 5}};
    vector<int> side(n);
    auto cross = [&] { int c = 0; for (auto [u, v] : e) c += side[u - 1] != side[v - 1]; return c; };
    auto shifts = [&] { string s; for (int x : side) s += char('1' + x); return s; };
    cout << "Quarrels: 1-2, 1-3, 2-3, 3-4, 3-5, 4-5.\n\n";
    cout << "| Move | Person | Foes beside | Foes across | Shifts of 1..5 afterwards | Cross quarrels |\n|---|---|---|---|---|---|\n";
    cout << "| start | | | | " << shifts() << " | " << cross() << " |\n";
    int k = 0;
    for (bool moved = true; moved;) {
        moved = false;
        for (int v = 1; v <= n; ++v) {
            int same = 0, other = 0;
            for (auto [a, b] : e) {
                if (a != v && b != v) continue;
                (side[a - 1] == side[b - 1] ? same : other)++;
            }
            if (same > other) {
                side[v - 1] ^= 1;
                moved = true;
                cout << "| " << ++k << " | " << v << " | " << same << " | " << other << " | " << shifts() << " | " << cross() << " |\n";
            }
        }
    }
}
