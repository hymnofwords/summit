#include <bits/stdc++.h>
#include "judge.h"
#include "rebuild.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    const vector<int> parent = rebuildTree(n, [&](int a, int b) {
        out << "? " << a << " " << b << endl;
        int d;
        in >> d;
        return d;
    });
    out << "!";
    for (int v = 2; v <= n; ++v) out << " " << parent[v];
    out << endl;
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
    long long asked = 0;
    string answer;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '!') { answer = line.size() > 2 ? line.substr(2) : ""; return {}; }
        int a, b;
        sscanf(line.c_str() + 2, "%d %d", &a, &b);
        ++asked;
        return {to_string(d[a][b])};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int log = 0;
    while ((1 << log) < n) ++log;
    cout << answer << (!judge.starved && asked <= n - 1 + n * (3LL * (log + 1)) ? " ok" : " over") << "\n";
}
