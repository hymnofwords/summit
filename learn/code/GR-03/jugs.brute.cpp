// Brute force: Bellman-Ford style relaxation of the six operations over all states until nothing changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int A, B, T;
    cin >> A >> B >> T;
    const int INF = 1e9;
    vector<vector<int>> d(A + 1, vector<int>(B + 1, INF));
    d[0][0] = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (int a = 0; a <= A; ++a)
            for (int b = 0; b <= B; ++b) {
                if (d[a][b] == INF) continue;
                int x = min(a, B - b), y = min(b, A - a);
                int nx[6][2] = {{A, b}, {a, B}, {0, b}, {a, 0}, {a - x, b + x}, {a + y, b - y}};
                for (auto& s : nx) if (d[a][b] + 1 < d[s[0]][s[1]]) { d[s[0]][s[1]] = d[a][b] + 1; changed = true; }
            }
    }
    int best = INF;
    for (int a = 0; a <= A; ++a) for (int b = 0; b <= B; ++b) if (a == T || b == T) best = min(best, d[a][b]);
    cout << (best == INF ? -1 : best) << "\n";
}
