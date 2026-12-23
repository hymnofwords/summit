#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
// friends[v] lists the people v quarrels with. Returns a shift (0 or 1) per person.
vector<int> split(const vector<vector<int>>& foes) {
    int n = static_cast<int>(foes.size());
    vector<int> side(n, 0);                       // everyone starts in shift 0
    bool moved = true;
    while (moved) {
        moved = false;
        for (int v = 0; v < n; ++v) {
            int same = 0;
            for (int u : foes[v]) same += side[u] == side[v];
            int other = static_cast<int>(foes[v].size()) - same;
            if (same > other) {                   // strictly more foes beside v than across
                side[v] ^= 1;                     // move v: cross quarrels grow by same - other
                moved = true;
            }
        }
    }
    return side;
}
// [endregion]

#ifndef NO_MAIN
// [region main]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> foes(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        foes[u - 1].push_back(v - 1);
        foes[v - 1].push_back(u - 1);
    }
    for (int s : split(foes)) cout << s + 1 << ' ';
    cout << '\n';
}
// [endregion]
#endif
