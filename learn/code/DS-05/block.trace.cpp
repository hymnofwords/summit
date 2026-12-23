#include <bits/stdc++.h>
using namespace std;
// The sample grid of the best-block problem with k = 2: every 2 x 2 block sum from the table.
int main() {
    vector<vector<long long>> g = {{3, -1, 4, 1, -5}, {-9, 2, 6, 5, 3}, {5, -8, 9, -7, 9}, {3, 2, -3, 8, 4}};
    int n = 4, m = 5, k = 2;
    vector<vector<long long>> pre(n + 1, vector<long long>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + g[i - 1][j - 1];
    cout << "| top-left of block | block sum from `pre` |\n|---|---:|\n";
    long long best = LLONG_MIN; int bi = 0, bj = 0;
    for (int i = k; i <= n; ++i)
        for (int j = k; j <= m; ++j) {
            long long s = pre[i][j] - pre[i - k][j] - pre[i][j - k] + pre[i - k][j - k];
            cout << "| (" << i - k << ", " << j - k << ") | " << s << " |\n";
            if (s > best) { best = s; bi = i - k; bj = j - k; }
        }
    cout << "\nThe best block starts at (" << bi << ", " << bj << ") and its sum is " << best << ".\n";
}
