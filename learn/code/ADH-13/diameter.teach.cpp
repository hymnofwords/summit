// The longest path of a hidden tree from distance questions: two sweeps.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
int diameter(istream& in, ostream& out, int n) {
    auto farthestFrom = [&](int root) {
        pair<int, int> best{0, root};                        // {distance, vertex}
        for (int v = 1; v <= n; ++v) {
            if (v == root) continue;
            out << "? " << root << " " << v << endl;
            int d;
            in >> d;
            best = max(best, {d, v});
        }
        return best;
    };
    const int end = farthestFrom(1).second;                  // one end of some longest path
    return farthestFrom(end).first;                          // at most 2n - 2 questions in all
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, 1000000));
    for (int v = 1; v <= n; ++v) d[v][v] = 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        d[a][b] = d[b][a] = 1;
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        int a, b;
        sscanf(line.c_str() + 2, "%d %d", &a, &b);
        ++asked;
        return {to_string(d[a][b])};
    });
    const int answer = diameter(judge.in, judge.out, n);
    cout << answer << (!judge.starved && asked <= 2 * n - 2 ? " ok" : " over") << "\n";
}
