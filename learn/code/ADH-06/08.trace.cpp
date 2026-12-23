#include <bits/stdc++.h>
using namespace std;
int main() {
    int len = 10;
    vector<pair<int, char>> b{{2, 'R'}, {5, 'L'}, {9, 'L'}};
    vector<int> x, v;
    for (auto [p, d] : b) x.push_back(2 * p), v.push_back(d == 'L' ? -1 : 1);
    vector<bool> gone(3);
    cout << "Wire length 10. Beads 1, 2, 3 at 2 (right), 5 (left), 9 (left).\n\n| Time | Bead 1 | Bead 2 | Bead 3 |\n|---|---|---|---|\n";
    for (int tick = 0; tick <= 24; ++tick) {
        vector<string> cell(3);
        for (int i = 0; i < 3; ++i) {
            if (gone[i]) { cell[i] = "gone"; continue; }
            bool fall = (x[i] == 0 && v[i] < 0) || (x[i] == 2 * len && v[i] > 0);
            string at = to_string(x[i] / 2) + (x[i] % 2 ? ".5" : "");
            cell[i] = at + (fall ? " falls" : "");
            if (fall) gone[i] = true;
        }
        bool event = tick == 0 || tick == 3;
        for (auto& c : cell) event |= c.find("falls") != string::npos;
        if (event) cout << "| " << tick / 2 << (tick % 2 ? ".5" : "") << " | " << cell[0] << " | " << cell[1] << " | " << cell[2] << " |\n";
        for (int i = 0; i < 3; ++i) for (int j = i + 1; j < 3; ++j) if (!gone[i] && !gone[j] && x[i] == x[j]) swap(v[i], v[j]);
        for (int i = 0; i < 3; ++i) if (!gone[i]) x[i] += v[i];
    }
}
