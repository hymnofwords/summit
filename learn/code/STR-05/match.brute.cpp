#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string p, t;
    cin >> p >> t;
    int m = p.size(), n = t.size();
    vector<vector<char>> d(m + 1, vector<char>(n + 1, 0));
    d[0][0] = 1;
    for (int i = 1; i <= m; ++i)
        for (int j = 0; j <= n; ++j) {
            if (p[i - 1] == '*') d[i][j] = d[i - 1][j] || (j && d[i][j - 1]);
            else d[i][j] = j && d[i - 1][j - 1] && (p[i - 1] == '?' || p[i - 1] == t[j - 1]);
        }
    cout << (d[m][n] ? "YES" : "NO") << "\n";
}
