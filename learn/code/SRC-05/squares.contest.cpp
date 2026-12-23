// Flower squares, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, T;
    cin >> n >> m >> T;
    vector<vector<int>> p(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; ++i) {
        string row; cin >> row;
        for (int j = 1; j <= m; ++j) p[i][j] = p[i-1][j] + p[i][j-1] - p[i-1][j-1] + (row[j-1] == '1');
    }
    // [region snippet]
    auto has = [&](int s) {                               // some s x s square with >= T flowers?
        for (int i = s; i <= n; ++i)
            for (int j = s; j <= m; ++j)
                if (p[i][j] - p[i-s][j] - p[i][j-s] + p[i-s][j-s] >= T) return true;
        return false;
    };
    int lo = 0, hi = min(n, m) + 1;                       // hi = one past the largest size: "yes" by decree
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        (has(mid) ? hi : lo) = mid;
    }
    cout << (hi > min(n, m) ? -1 : hi) << "\n";
    // [endregion]
}
