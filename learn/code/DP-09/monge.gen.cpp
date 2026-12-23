#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), m = R(1, 7), d = R(1, 6);
    cout << n << " " << m << "\n";
    vector<int> row(n), col(m);
    for (int& v : row) v = R(-20, 20);
    for (int& v : col) v = R(-20, 20);
    vector<vector<int>> g(n, vector<int>(m, 0));
    for (int i = 1; i < n; ++i)
        for (int j = 1; j < m; ++j) g[i][j] = g[i - 1][j] + g[i][j - 1] - g[i - 1][j - 1] + (R(1, d) == 1 ? R(1, 5) : 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) cout << row[i] + col[j] - g[i][j] << " ";
        cout << "\n";
    }
}
