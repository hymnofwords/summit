#include <bits/stdc++.h>
using namespace std;
// [region snippet]
double expectedDraws(int ones, int twos, int threes) {
    int n = ones + twos + threes;
    // e[c][b][a]: expected draws when a jars hold 1 cookie, b hold 2, c hold 3
    vector<vector<vector<double>>> e(threes + 1, vector<vector<double>>(n + 1, vector<double>(n + 1, 0)));
    for (int c = 0; c <= threes; ++c)
        for (int b = 0; b + c <= n; ++b)
            for (int a = 0; a + b + c <= n; ++a) {
                int full = a + b + c;
                if (full == 0) continue;
                double sum = n;
                if (a) sum += a * e[c][b][a - 1];
                if (b) sum += b * e[c][b - 1][a + 1];
                if (c) sum += c * e[c - 1][b + 1][a];
                e[c][b][a] = sum / full;
            }
    return e[threes][twos][ones];
}
// [endregion]
int main() {
    int n;
    cin >> n;
    int cnt[4] = {0, 0, 0, 0};
    for (int i = 0; i < n; ++i) { int x; cin >> x; cnt[x]++; }
    printf("%.9f\n", expectedDraws(cnt[1], cnt[2], cnt[3]));
}
